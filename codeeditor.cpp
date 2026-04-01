#include "codeeditor.h"
#include <QPainter>
#include <QTextBlock>
#include <QColor>
#include <QFont>
#include <QKeyEvent>
#include <QAbstractItemView>
#include <QScrollBar>

// ==================== 代码补全词库定义 ====================
const QMap<QString, QStringList> COMPLETION_WORDS = {
    // C/C++ 补全词库
    {"cpp", {
                "char", "class", "const", "double", "enum", "explicit", "friend", "inline",
                "int", "long", "namespace", "operator", "private", "protected", "public",
                "short", "signals", "signed", "slots", "static", "struct", "template",
                "typedef", "typename", "union", "unsigned", "virtual", "void", "volatile",
                "bool", "if", "else", "switch", "case", "default", "for", "while", "do",
                "return", "break", "continue", "new", "delete", "try", "catch", "throw",
                "include", "using", "namespace", "std", "cout", "cin", "endl", "vector",
                "string", "map", "set", "list", "array", "algorithm", "sort", "find",
                "main", "printf", "scanf", "fopen", "fclose", "fprintf", "fscanf"
            }},
    // C 补全词库
    {"c", {
              "char", "int", "long", "short", "float", "double", "void", "unsigned",
              "signed", "static", "const", "volatile", "typedef", "struct", "union",
              "enum", "if", "else", "switch", "case", "default", "for", "while", "do",
              "return", "break", "continue", "goto", "sizeof", "main", "printf",
              "scanf", "fopen", "fclose", "fprintf", "fscanf", "malloc", "free",
              "memcpy", "memset", "strcpy", "strlen", "strcmp"
          }},
    // Python 补全词库
    {"python", {
                   "def", "class", "import", "from", "as", "if", "elif", "else", "for",
                   "while", "break", "continue", "return", "print", "True", "False", "None",
                   "try", "except", "finally", "raise", "with", "pass", "del", "global",
                   "nonlocal", "is", "in", "not", "and", "or", "lambda", "yield", "async",
                   "await", "list", "dict", "tuple", "set", "str", "int", "float", "bool",
                   "len", "range", "enumerate", "zip", "map", "filter", "sum", "max", "min",
                   "open", "read", "write", "close", "append", "extend", "pop", "remove",
                   "keys", "values", "items"
               }},
    // Java 补全词库
    {"java", {
                 "abstract", "assert", "boolean", "break", "byte", "case", "catch", "char",
                 "class", "const", "continue", "default", "do", "double", "else", "enum",
                 "extends", "final", "finally", "float", "for", "if", "goto", "implements",
                 "import", "instanceof", "int", "interface", "long", "native", "new",
                 "package", "private", "protected", "public", "return", "short", "static",
                 "strictfp", "super", "switch", "synchronized", "this", "throw", "throws",
                 "transient", "try", "void", "volatile", "while", "System", "out", "println",
                 "String", "Integer", "Double", "Boolean", "ArrayList", "HashMap", "List",
                 "Map", "Set", "Iterator", "Scanner", "main", "args"
             }},
    // JavaScript 补全词库
    {"javascript", {
                       "var", "let", "const", "function", "class", "if", "else", "switch", "case",
                       "default", "for", "while", "do", "break", "continue", "return", "try",
                       "catch", "finally", "throw", "new", "delete", "typeof", "in", "instanceof",
                       "true", "false", "null", "undefined", "this", "async", "await", "import",
                       "export", "from", "console", "log", "alert", "prompt", "confirm",
                       "Array", "Object", "String", "Number", "Boolean", "parseInt", "parseFloat",
                       "push", "pop", "shift", "unshift", "forEach", "map", "filter", "reduce",
                       "keys", "values", "entries"
                   }}
};

// ==================== CodeEditor 实现 ====================
CodeEditor::CodeEditor(QWidget *parent)
    : QPlainTextEdit(parent)
    , lineNumberArea(new LineNumberArea(this))
    , highlighter(nullptr)
    , currentLanguage("cpp")
    , completer(new QCompleter(this))
    , completionModel(new QStringListModel(this))
{
    // 编辑器基础配置
    setFont(QFont("Consolas", 11));
    setTabStopDistance(40);                // 制表符宽度（4个空格）
    setLineWrapMode(QPlainTextEdit::NoWrap); // 禁用自动换行
    setCursorWidth(2);                      // 光标宽度
    setUndoRedoEnabled(true);               // 启用撤销/重做

    // 初始化代码补全功能
    completer->setModel(completionModel);
    completer->setCaseSensitivity(Qt::CaseInsensitive); // 不区分大小写
    completer->setWrapAround(false);                    // 不循环补全
    completer->setWidget(this);                         // 绑定到编辑器
    connect(completer, QOverload<const QString&>::of(&QCompleter::activated),
            this, &CodeEditor::insertCompletion);

    // 行号区域信号连接
    connect(this, &CodeEditor::blockCountChanged, this, &CodeEditor::updateLineNumberAreaWidth);
    connect(this, &CodeEditor::updateRequest, this, &CodeEditor::updateLineNumberArea);
    connect(this, &CodeEditor::cursorPositionChanged, this, &CodeEditor::highlightCurrentLine);

    // 初始化行号宽度 + 高亮当前行
    updateLineNumberAreaWidth(0);
    highlightCurrentLine();

    // 默认加载C++语法高亮和补全词库
    setLanguage("cpp");
}

// 设置代码语言（同步更新高亮和补全词库）
void CodeEditor::setLanguage(const QString &lang)
{
    currentLanguage = lang;

    // 释放旧的高亮器
    if (highlighter) {
        delete highlighter;
        highlighter = nullptr;
    }

    // 创建新的高亮器
    highlighter = new BasicSyntaxHighlighter(document(), lang);

    // 更新补全词库
    updateCompleterModel();
}

// 初始化补全词库
void CodeEditor::initCompletionWords()
{
    if (COMPLETION_WORDS.contains(currentLanguage)) {
        completionModel->setStringList(COMPLETION_WORDS[currentLanguage]);
    } else {
        completionModel->setStringList(COMPLETION_WORDS["cpp"]); // 默认C++
    }
}

// 更新补全词库模型
void CodeEditor::updateCompleterModel()
{
    initCompletionWords();
}

// 获取光标下的单词（用于补全）
QString CodeEditor::textUnderCursor() const
{
    QTextCursor cursor = textCursor();
    cursor.select(QTextCursor::WordUnderCursor);
    return cursor.selectedText();
}

// 插入补全内容
void CodeEditor::insertCompletion(const QString &completion)
{
    if (completer->widget() != this)
        return;

    QTextCursor cursor = textCursor();
    int extra = completion.length() - completer->completionPrefix().length();
    cursor.movePosition(QTextCursor::Left);
    cursor.movePosition(QTextCursor::EndOfWord);
    cursor.insertText(completion.right(extra));
    setTextCursor(cursor);
}

// 重写按键事件，触发补全
void CodeEditor::keyPressEvent(QKeyEvent *e)
{
    // 如果补全框已显示，优先处理补全操作
    if (completer->popup()->isVisible()) {
        switch (e->key()) {
        case Qt::Key_Enter:
        case Qt::Key_Return:
        case Qt::Key_Escape:
        case Qt::Key_Tab:
            e->ignore(); // 让completer处理这些按键
            return;
        default:
            break;
        }
    }

    // 处理普通按键
    bool isShortcut = ((e->modifiers() & Qt::ControlModifier) && e->key() == Qt::Key_Space);
    if (!isShortcut) {
        QPlainTextEdit::keyPressEvent(e); // 正常处理按键
    }

    // 触发补全的条件：Ctrl+空格 或 输入字母/下划线
    const QString completionPrefix = textUnderCursor();
    if (completionPrefix.length() < 1 && !isShortcut)
        return;

    // 显示补全框（Ctrl+空格 强制显示，输入1个字符以上自动显示）
    if (isShortcut || (completionPrefix.length() >= 1 && !e->text().isEmpty())) {
        if (completionPrefix != completer->completionPrefix()) {
            completer->setCompletionPrefix(completionPrefix);
            completer->popup()->setCurrentIndex(completer->completionModel()->index(0, 0));
        }

        // 定位补全框位置
        QRect cr = cursorRect();
        cr.setWidth(completer->popup()->sizeHintForColumn(0)
                    + completer->popup()->verticalScrollBar()->sizeHint().width());
        completer->complete(cr); // 显示补全框
    }
}

// 计算行号区域宽度
int CodeEditor::lineNumberAreaWidth()
{
    int digits = 1;
    int max = qMax(1, blockCount());
    while (max >= 10) {
        max /= 10;
        ++digits;
    }

    int space = 3 + fontMetrics().horizontalAdvance(QLatin1Char('9')) * digits;
    return space;
}

// 更新行号区域宽度
void CodeEditor::updateLineNumberAreaWidth(int /* newBlockCount */)
{
    setViewportMargins(lineNumberAreaWidth(), 0, 0, 0);
}

// 更新行号区域
void CodeEditor::updateLineNumberArea(const QRect &rect, int dy)
{
    if (dy) {
        lineNumberArea->scroll(0, dy);
    } else {
        lineNumberArea->update(0, rect.y(), lineNumberArea->width(), rect.height());
    }

    if (rect.contains(viewport()->rect())) {
        updateLineNumberAreaWidth(0);
    }
}

// 窗口大小变化适配
void CodeEditor::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);

    QRect cr = contentsRect();
    lineNumberArea->setGeometry(QRect(cr.left(), cr.top(), lineNumberAreaWidth(), cr.height()));
}

// 高亮当前行
void CodeEditor::highlightCurrentLine()
{
    QList<QTextEdit::ExtraSelection> extraSelections;

    if (!isReadOnly()) {
        QTextEdit::ExtraSelection selection;

        // 行高亮颜色（适配深浅主题）
        QColor lineColor = palette().color(QPalette::Base).darker(105);
        selection.format.setBackground(lineColor);
        selection.format.setProperty(QTextFormat::FullWidthSelection, true);
        selection.cursor = textCursor();
        selection.cursor.clearSelection();
        extraSelections.append(selection);
    }

    setExtraSelections(extraSelections);
}

// 绘制行号区域
void CodeEditor::lineNumberAreaPaintEvent(QPaintEvent *event)
{
    QPainter painter(lineNumberArea);
    painter.fillRect(event->rect(), palette().color(QPalette::AlternateBase)); // 行号背景色

    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());

    // 绘制行号
    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            painter.setPen(palette().color(QPalette::Text).lighter(80)); // 行号文字颜色
            painter.drawText(0, top, lineNumberArea->width() - 3, fontMetrics().height(),
                             Qt::AlignRight, number);
        }

        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}

// ==================== BasicSyntaxHighlighter 实现 ====================
BasicSyntaxHighlighter::BasicSyntaxHighlighter(QTextDocument *parent, const QString &lang)
    : QSyntaxHighlighter(parent)
    , m_currentLanguage(lang) // 初始化当前语言成员变量
{
    // 初始化高亮样式
    // 1. 关键字样式
    keywordFormat.setForeground(QColor(120, 120, 240)); // 深蓝色
    keywordFormat.setFontWeight(QFont::Bold);

    // 2. 类名样式
    classFormat.setForeground(QColor(200, 100, 200)); // 紫红色
    classFormat.setFontWeight(QFont::Bold);

    // 3. 注释样式
    singleLineCommentFormat.setForeground(QColor(100, 180, 100)); // 绿色
    multiLineCommentFormat.setForeground(QColor(100, 180, 100)); // 绿色

    // 4. 字符串样式
    quotationFormat.setForeground(QColor(220, 100, 100)); // 红色

    // 5. 函数名样式
    functionFormat.setForeground(QColor(100, 180, 180)); // 青色
    functionFormat.setFontItalic(true);

    // 6. 数字样式
    numberFormat.setForeground(QColor(180, 120, 80)); // 橙色

    // 多行注释正则
    commentStartExpression = QRegularExpression("/\\*");
    commentEndExpression = QRegularExpression("\\*/");

    // 根据语言加载高亮规则
    if (lang == "cpp" || lang == "c") {
        initCppRules();
    } else if (lang == "python") {
        initPythonRules();
    } else if (lang == "java") {
        initJavaRules();
    } else if (lang == "javascript") {
        initJsRules();
    }
}

// C/C++ 高亮规则初始化
void BasicSyntaxHighlighter::initCppRules()
{
    // 关键字列表
    QStringList keywordPatterns = {
        "\\bchar\\b", "\\bclass\\b", "\\bconst\\b", "\\bdouble\\b", "\\benum\\b",
        "\\bexplicit\\b", "\\bfriend\\b", "\\binline\\b", "\\bint\\b", "\\blong\\b",
        "\\bnamespace\\b", "\\boperator\\b", "\\bprivate\\b", "\\bprotected\\b",
        "\\bpublic\\b", "\\bshort\\b", "\\bsignals\\b", "\\bsigned\\b", "\\bslots\\b",
        "\\bstatic\\b", "\\bstruct\\b", "\\btemplate\\b", "\\btypedef\\b", "\\btypename\\b",
        "\\bunion\\b", "\\bunsigned\\b", "\\bvirtual\\b", "\\bvoid\\b", "\\bvolatile\\b",
        "\\bbool\\b", "\\bif\\b", "\\belse\\b", "\\bswitch\\b", "\\bcase\\b", "\\bdefault\\b",
        "\\bfor\\b", "\\bwhile\\b", "\\bdo\\b", "\\breturn\\b", "\\bbreak\\b", "\\bcontinue\\b",
        "\\bnew\\b", "\\bdelete\\b", "\\btry\\b", "\\bcatch\\b", "\\bthrow\\b"
    };

    // 添加关键字规则
    for (const QString &pattern : keywordPatterns) {
        HighlightingRule rule;
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    // 类名规则（Q开头的Qt类 + 自定义类）
    HighlightingRule rule;
    rule.pattern = QRegularExpression("\\bQ[A-Za-z]+\\b");
    rule.format = classFormat;
    highlightingRules.append(rule);

    // 数字规则
    rule.pattern = QRegularExpression("\\b\\d+\\.?\\d*\\b");
    rule.format = numberFormat;
    highlightingRules.append(rule);

    // 字符串规则（双引号）
    rule.pattern = QRegularExpression("\".*\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);

    // 字符规则（单引号）
    rule.pattern = QRegularExpression("'.*'");
    rule.format = quotationFormat;
    highlightingRules.append(rule);

    // 单行注释规则（//）
    rule.pattern = QRegularExpression("//[^\n]*");
    rule.format = singleLineCommentFormat;
    highlightingRules.append(rule);

    // 函数名规则
    rule.pattern = QRegularExpression("\\b[A-Za-z0-9_]+(?=\\()");
    rule.format = functionFormat;
    highlightingRules.append(rule);
}

// Python 高亮规则初始化
void BasicSyntaxHighlighter::initPythonRules()
{
    QStringList keywordPatterns = {
        "\\bdef\\b", "\\bclass\\b", "\\bimport\\b", "\\bfrom\\b", "\\bas\\b",
        "\\bif\\b", "\\belif\\b", "\\belse\\b", "\\bfor\\b", "\\bwhile\\b",
        "\\bbreak\\b", "\\bcontinue\\b", "\\breturn\\b", "\\bprint\\b",
        "\\bTrue\\b", "\\bFalse\\b", "\\bNone\\b", "\\btry\\b", "\\bexcept\\b",
        "\\bfinally\\b", "\\braise\\b", "\\bwith\\b", "\\bpass\\b", "\\bdel\\b",
        "\\bglobal\\b", "\\bnonlocal\\b", "\\bis\\b", "\\bin\\b", "\\bnot\\b",
        "\\band\\b", "\\bor\\b", "\\blambda\\b", "\\byield\\b", "\\basync\\b", "\\bawait\\b"
    };

    // 添加关键字规则
    for (const QString &pattern : keywordPatterns) {
        HighlightingRule rule;
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    // 数字规则
    HighlightingRule rule;
    rule.pattern = QRegularExpression("\\b\\d+\\.?\\d*\\b");
    rule.format = numberFormat;
    highlightingRules.append(rule);

    // 字符串规则（双引号/单引号）
    rule.pattern = QRegularExpression("\".*\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);
    rule.pattern = QRegularExpression("'.*'");
    highlightingRules.append(rule);

    // 单行注释规则（#）
    rule.pattern = QRegularExpression("#[^\n]*");
    rule.format = singleLineCommentFormat;
    highlightingRules.append(rule);

    // 函数名规则
    rule.pattern = QRegularExpression("\\b[A-Za-z0-9_]+(?=\\()");
    rule.format = functionFormat;
    highlightingRules.append(rule);
}

// Java 高亮规则初始化
void BasicSyntaxHighlighter::initJavaRules()
{
    QStringList keywordPatterns = {
        "\\babstract\\b", "\\bassert\\b", "\\bboolean\\b", "\\bbreak\\b", "\\bbyte\\b",
        "\\bcase\\b", "\\bcatch\\b", "\\bchar\\b", "\\bclass\\b", "\\bconst\\b",
        "\\bcontinue\\b", "\\bdefault\\b", "\\bdo\\b", "\\bdouble\\b", "\\belse\\b",
        "\\benum\\b", "\\bextends\\b", "\\bfinal\\b", "\\bfinally\\b", "\\bfloat\\b",
        "\\bfor\\b", "\\bif\\b", "\\bgoto\\b", "\\bimplements\\b", "\\bimport\\b",
        "\\binstanceof\\b", "\\bint\\b", "\\binterface\\b", "\\blong\\b", "\\bnative\\b",
        "\\bnew\\b", "\\bpackage\\b", "\\bprivate\\b", "\\bprotected\\b", "\\bpublic\\b",
        "\\breturn\\b", "\\bshort\\b", "\\bstatic\\b", "\\bstrictfp\\b", "\\bsuper\\b",
        "\\bswitch\\b", "\\bsynchronized\\b", "\\bthis\\b", "\\bthrow\\b", "\\bthrows\\b",
        "\\btransient\\b", "\\btry\\b", "\\bvoid\\b", "\\bvolatile\\b", "\\bwhile\\b"
    };

    // 复用C++的规则结构
    for (const QString &pattern : keywordPatterns) {
        HighlightingRule rule;
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    HighlightingRule rule;
    // 数字规则
    rule.pattern = QRegularExpression("\\b\\d+\\.?\\d*\\b");
    rule.format = numberFormat;
    highlightingRules.append(rule);

    // 字符串规则
    rule.pattern = QRegularExpression("\".*\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);

    // 单行注释规则
    rule.pattern = QRegularExpression("//[^\n]*");
    rule.format = singleLineCommentFormat;
    highlightingRules.append(rule);

    // 函数名规则
    rule.pattern = QRegularExpression("\\b[A-Za-z0-9_]+(?=\\()");
    rule.format = functionFormat;
    highlightingRules.append(rule);
}

// JavaScript 高亮规则初始化
void BasicSyntaxHighlighter::initJsRules()
{
    QStringList keywordPatterns = {
        "\\bvar\\b", "\\blet\\b", "\\bconst\\b", "\\bfunction\\b", "\\bclass\\b",
        "\\bif\\b", "\\belse\\b", "\\bswitch\\b", "\\bcase\\b", "\\bdefault\\b",
        "\\bfor\\b", "\\bwhile\\b", "\\bdo\\b", "\\bbreak\\b", "\\bcontinue\\b",
        "\\breturn\\b", "\\btry\\b", "\\bcatch\\b", "\\bfinally\\b", "\\bthrow\\b",
        "\\bnew\\b", "\\bdelete\\b", "\\btypeof\\b", "\\bin\\b", "\\binstanceof\\b",
        "\\btrue\\b", "\\bfalse\\b", "\\bnull\\b", "\\bundefined\\b", "\\bthis\\b",
        "\\basync\\b", "\\bawait\\b", "\\bimport\\b", "\\bexport\\b", "\\bfrom\\b"
    };

    // 复用Python的规则结构
    for (const QString &pattern : keywordPatterns) {
        HighlightingRule rule;
        rule.pattern = QRegularExpression(pattern);
        rule.format = keywordFormat;
        highlightingRules.append(rule);
    }

    HighlightingRule rule;
    // 数字规则
    rule.pattern = QRegularExpression("\\b\\d+\\.?\\d*\\b");
    rule.format = numberFormat;
    highlightingRules.append(rule);

    // 字符串规则
    rule.pattern = QRegularExpression("\".*\"");
    rule.format = quotationFormat;
    highlightingRules.append(rule);
    rule.pattern = QRegularExpression("'.*'");
    highlightingRules.append(rule);

    // 单行注释规则
    rule.pattern = QRegularExpression("//[^\n]*");
    rule.format = singleLineCommentFormat;
    highlightingRules.append(rule);

    // 函数名规则
    rule.pattern = QRegularExpression("\\b[A-Za-z0-9_]+(?=\\()");
    rule.format = functionFormat;
    highlightingRules.append(rule);
}

// 核心高亮逻辑
void BasicSyntaxHighlighter::highlightBlock(const QString &text)
{
    // 应用所有单行高亮规则
    for (const HighlightingRule &rule : qAsConst(highlightingRules)) {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext()) {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }

    // 处理多行注释（仅C/C++/Java/JS）
    if (m_currentLanguage != "python") { // 修复：使用m_currentLanguage
        setCurrentBlockState(0);

        int startIndex = 0;
        if (previousBlockState() != 1) {
            startIndex = text.indexOf(commentStartExpression);
        }

        while (startIndex >= 0) {
            QRegularExpressionMatch match = commentEndExpression.match(text, startIndex);
            int endIndex = match.capturedStart();
            int commentLength = 0;

            if (endIndex == -1) {
                setCurrentBlockState(1);
                commentLength = text.length() - startIndex;
            } else {
                commentLength = endIndex - startIndex + match.capturedLength();
            }

            setFormat(startIndex, commentLength, multiLineCommentFormat);
            startIndex = text.indexOf(commentStartExpression, startIndex + commentLength);
        }
    }
}
