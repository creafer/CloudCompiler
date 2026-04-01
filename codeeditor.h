#ifndef CODEEDITOR_H
#define CODEEDITOR_H

#include <QPlainTextEdit>
#include <QSyntaxHighlighter>
#include <QRegularExpression>
#include <QCompleter>
#include <QStringListModel>

// 行号侧边栏组件
class LineNumberArea;

// 代码编辑器核心类（支持语法高亮、行号、自定义语言、代码补全）
class CodeEditor : public QPlainTextEdit
{
    Q_OBJECT

public:
    explicit CodeEditor(QWidget *parent = nullptr);

    // 核心功能
    void setLanguage(const QString &lang);       // 设置代码语言（切换高亮规则+补全词库）
    void lineNumberAreaPaintEvent(QPaintEvent *event); // 行号绘制
    int lineNumberAreaWidth();                   // 计算行号区域宽度

protected:
    void resizeEvent(QResizeEvent *event) override; // 窗口大小变化适配
    void keyPressEvent(QKeyEvent *e) override;      // 重写按键事件触发补全

private slots:
    void updateLineNumberAreaWidth(int newBlockCount); // 更新行号宽度
    void highlightCurrentLine();                       // 高亮当前行
    void updateLineNumberArea(const QRect &rect, int dy); // 更新行号区域
    void insertCompletion(const QString &completion);   // 插入补全内容
    void updateCompleterModel();                        // 更新补全词库

private:
    QWidget *lineNumberArea;          // 行号侧边栏
    QSyntaxHighlighter *highlighter;  // 语法高亮器
    QString currentLanguage;          // 当前代码语言
    QCompleter *completer;            // 代码补全器
    QStringListModel *completionModel;// 补全词库模型

    // 获取当前光标前的单词（用于补全）
    QString textUnderCursor() const;
    // 初始化补全词库
    void initCompletionWords();
};

// 行号侧边栏实现
class LineNumberArea : public QWidget
{
public:
    explicit LineNumberArea(CodeEditor *editor) : QWidget(editor), codeEditor(editor) {}

    QSize sizeHint() const override {
        return QSize(codeEditor->lineNumberAreaWidth(), 0);
    }

protected:
    void paintEvent(QPaintEvent *event) override {
        codeEditor->lineNumberAreaPaintEvent(event);
    }

private:
    CodeEditor *codeEditor;
};

// 通用语法高亮器（支持C/C++、Python、Java、JavaScript）
class BasicSyntaxHighlighter : public QSyntaxHighlighter
{
    Q_OBJECT

public:
    explicit BasicSyntaxHighlighter(QTextDocument *parent = nullptr, const QString &lang = "cpp");

protected:
    void highlightBlock(const QString &text) override; // 核心高亮逻辑

private:
    // 高亮规则结构体
    struct HighlightingRule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };
    QVector<HighlightingRule> highlightingRules;

    // 多行注释匹配
    QRegularExpression commentStartExpression;
    QRegularExpression commentEndExpression;

    // 高亮样式定义
    QTextCharFormat keywordFormat;        // 关键字
    QTextCharFormat classFormat;          // 类名
    QTextCharFormat singleLineCommentFormat; // 单行注释
    QTextCharFormat multiLineCommentFormat; // 多行注释
    QTextCharFormat quotationFormat;      // 字符串
    QTextCharFormat functionFormat;       // 函数名
    QTextCharFormat numberFormat;         // 数字

    // 当前语言成员变量
    QString m_currentLanguage;

    // 语言规则初始化
    void initCppRules();    // C/C++规则
    void initPythonRules(); // Python规则
    void initJavaRules();   // Java规则
    void initJsRules();     // JavaScript规则
};

#endif // CODEEDITOR_H
