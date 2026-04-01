#include "codehighlighter.h"

CodeHighlighter::CodeHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
    , currentLanguage("cpp")
{
    // 初始化格式
    keywordFormat.setForeground(Qt::darkBlue);
    keywordFormat.setFontWeight(QFont::Bold);

    classFormat.setForeground(Qt::darkMagenta);
    classFormat.setFontWeight(QFont::Bold);

    singleLineCommentFormat.setForeground(Qt::darkGreen);

    quotationFormat.setForeground(Qt::darkRed);

    functionFormat.setForeground(Qt::blue);

    numberFormat.setForeground(Qt::darkCyan);

    preprocessorFormat.setForeground(Qt::darkYellow);

    setLanguage("cpp");
}

void CodeHighlighter::setLanguage(const QString &language)
{
    currentLanguage = language;
    rules.clear();

    if (language == "cpp") {
        setupCPPRules();
    } else if (language == "python") {
        setupPythonRules();
    } else if (language == "java") {
        setupJavaRules();
    } else if (language == "javascript") {
        setupJavaScriptRules();
    } else if (language == "c") {
        setupCRules();
    }

    setupCommonRules();

    rehighlight();
}

void CodeHighlighter::setupCPPRules()
{
    HighlightRule rule;

    // 预处理指令
    rule.pattern = QRegularExpression(R"(^\s*#\s*\w+)");
    rule.format = preprocessorFormat;
    rules.append(rule);

    // C++关键字
    QStringList cppKeywords = {
        "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
        "bool", "break", "case", "catch", "char", "class", "compl", "const",
        "constexpr", "const_cast", "continue", "decltype", "default", "delete",
        "do", "double", "dynamic_cast", "else", "enum", "explicit", "export",
        "extern", "false", "float", "for", "friend", "goto", "if", "inline",
        "int", "long", "mutable", "namespace", "new", "noexcept", "not", "not_eq",
        "nullptr", "operator", "or", "or_eq", "private", "protected", "public",
        "register", "reinterpret_cast", "return", "short", "signed", "sizeof",
        "static", "static_assert", "static_cast", "struct", "switch", "template",
        "this", "thread_local", "throw", "true", "try", "typedef", "typeid",
        "typename", "union", "unsigned", "using", "virtual", "void", "volatile",
        "wchar_t", "while", "xor", "xor_eq"
    };

    for (const QString &keyword : cppKeywords) {
        rule.pattern = QRegularExpression("\\b" + keyword + "\\b");
        rule.format = keywordFormat;
        rules.append(rule);
    }
}

void CodeHighlighter::setupPythonRules()
{
    HighlightRule rule;

    // Python关键字
    QStringList pythonKeywords = {
        "False", "None", "True", "and", "as", "assert", "async", "await",
        "break", "class", "continue", "def", "del", "elif", "else",
        "except", "finally", "for", "from", "global", "if", "import",
        "in", "is", "lambda", "nonlocal", "not", "or", "pass", "raise",
        "return", "try", "while", "with", "yield"
    };

    for (const QString &keyword : pythonKeywords) {
        rule.pattern = QRegularExpression("\\b" + keyword + "\\b");
        rule.format = keywordFormat;
        rules.append(rule);
    }
}

void CodeHighlighter::setupJavaRules()
{
    HighlightRule rule;

    // Java关键字
    QStringList javaKeywords = {
        "abstract", "assert", "boolean", "break", "byte", "case", "catch",
        "char", "class", "const", "continue", "default", "do", "double",
        "else", "enum", "extends", "final", "finally", "float", "for",
        "goto", "if", "implements", "import", "instanceof", "int",
        "interface", "long", "native", "new", "package", "private",
        "protected", "public", "return", "short", "static", "strictfp",
        "super", "switch", "synchronized", "this", "throw", "throws",
        "transient", "try", "void", "volatile", "while"
    };

    for (const QString &keyword : javaKeywords) {
        rule.pattern = QRegularExpression("\\b" + keyword + "\\b");
        rule.format = keywordFormat;
        rules.append(rule);
    }
}

void CodeHighlighter::setupJavaScriptRules()
{
    HighlightRule rule;

    // JavaScript关键字
    QStringList jsKeywords = {
        "break", "case", "catch", "class", "const", "continue", "debugger",
        "default", "delete", "do", "else", "export", "extends", "finally",
        "for", "function", "if", "import", "in", "instanceof", "new",
        "return", "super", "switch", "this", "throw", "try", "typeof",
        "var", "void", "while", "with", "yield", "let", "static", "await"
    };

    for (const QString &keyword : jsKeywords) {
        rule.pattern = QRegularExpression("\\b" + keyword + "\\b");
        rule.format = keywordFormat;
        rules.append(rule);
    }
}

void CodeHighlighter::setupCRules()
{
    HighlightRule rule;

    // C关键字
    QStringList cKeywords = {
        "auto", "break", "case", "char", "const", "continue", "default",
        "do", "double", "else", "enum", "extern", "float", "for", "goto",
        "if", "int", "long", "register", "return", "short", "signed",
        "sizeof", "static", "struct", "switch", "typedef", "union",
        "unsigned", "void", "volatile", "while"
    };

    for (const QString &keyword : cKeywords) {
        rule.pattern = QRegularExpression("\\b" + keyword + "\\b");
        rule.format = keywordFormat;
        rules.append(rule);
    }
}

void CodeHighlighter::setupCommonRules()
{
    HighlightRule rule;

    // 单行注释
    rule.pattern = QRegularExpression("//[^\n]*");
    rule.format = singleLineCommentFormat;
    rules.append(rule);

    // 多行注释
    commentStartExpression = QRegularExpression("/\\*");
    commentEndExpression = QRegularExpression("\\*/");

    // 字符串
    rule.pattern = QRegularExpression("\"[^\"]*\"");
    rule.format = quotationFormat;
    rules.append(rule);

    rule.pattern = QRegularExpression("'[^']*'");
    rule.format = quotationFormat;
    rules.append(rule);

    // 数字
    rule.pattern = QRegularExpression("\\b\\d+\\b");
    rule.format = numberFormat;
    rules.append(rule);

    // 函数
    rule.pattern = QRegularExpression("\\b[A-Za-z_][A-Za-z0-9_]*\\b(?=\\s*\\()");
    rule.format = functionFormat;
    rules.append(rule);
}

void CodeHighlighter::highlightBlock(const QString &text)
{
    // 应用规则
    for (const HighlightRule &rule : qAsConst(rules)) {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext()) {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }

    // 处理多行注释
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

        setFormat(startIndex, commentLength, singleLineCommentFormat);
        startIndex = text.indexOf(commentStartExpression, startIndex + commentLength);
    }
}
