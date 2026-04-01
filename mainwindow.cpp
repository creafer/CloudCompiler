#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFont>
#include <QMessageBox>
#include <QDebug>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDateTime>
#include <QTextBlock>
#include <QPalette>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QInputDialog>
#include <QStatusBar>
#include <QFileDialog>
#include <QShortcut>
#include <QFile>
#include <QTextStream>
#include <QApplication>

// 常量定义（集中管理，便于修改）
const QString DEFAULT_API_URL = "http://47.99.122.232/compile";
const int MAX_COMPILE_HISTORY = 10;    // 最大历史记录数
const int MAX_OUTPUT_LINES = 2000;     // 输出框最大行数
const int NETWORK_TIMEOUT = 30000;     // 网络超时（30秒）

// 深色主题CSS（完整适配）
const QString DARK_THEME_CSS = R"(
/* 主窗口 */
QMainWindow {
    background-color: #2b2b2b;
    color: #d4d4d4;
}

/* 分组框 */
QGroupBox {
    border: 1px solid #555;
    border-radius: 5px;
    margin-top: 10px;
    padding-top: 10px;
    font-weight: bold;
    color: #d4d4d4;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 10px;
    padding: 0 5px;
    color: #d4d4d4;
}

/* 按钮 */
QPushButton {
    background-color: #3c3c3c;
    color: #d4d4d4;
    border: 1px solid #555;
    border-radius: 4px;
    padding: 5px 10px;
    min-height: 28px;
}
QPushButton:hover {
    background-color: #4c4c4c;
    border: 1px solid #666;
}
QPushButton:pressed {
    background-color: #2c2c2c;
}
QPushButton:disabled {
    background-color: #555;
    color: #888;
}
QPushButton#compileButton {
    background-color: #007acc;
    border: 1px solid #0099ff;
}
QPushButton#compileButton:hover {
    background-color: #0088dd;
}

/* 下拉框 */
QComboBox {
    background-color: #3c3c3c;
    color: #d4d4d4;
    border: 1px solid #555;
    border-radius: 4px;
    padding: 3px;
    min-width: 120px;
}
QComboBox:hover {
    border: 1px solid #666;
}
QComboBox::drop-down {
    border: none;
}
QComboBox::down-arrow {
    image: url(:/icons/arrow_down.png);
    width: 12px;
    height: 12px;
}
QComboBox QAbstractItemView {
    background-color: #3c3c3c;
    color: #d4d4d4;
    selection-background-color: #007acc;
    border: 1px solid #555;
    outline: none;
}

/* 单行输入框 */
QLineEdit {
    background-color: #3c3c3c;
    color: #d4d4d4;
    border: 1px solid #555;
    border-radius: 4px;
    padding: 5px;
    selection-background-color: #007acc;
}
QLineEdit:hover {
    border: 1px solid #666;
}
QLineEdit::placeholder {
    color: #888;
}

/* 多行文本框 */
QTextEdit, QPlainTextEdit {
    background-color: #1e1e1e;
    color: #d4d4d4;
    border: 1px solid #555;
    border-radius: 4px;
    font-family: 'Consolas', 'Monaco', 'Courier New', monospace;
    selection-background-color: #264f78;
    outline: none;
}

/* 状态栏 */
QStatusBar {
    background-color: #2b2b2b;
    color: #d4d4d4;
    border-top: 1px solid #555;
}
QStatusBar QLabel {
    color: #d4d4d4;
    padding: 0 5px;
}

/* 标签 */
QLabel {
    color: #d4d4d4;
}

/* 菜单栏 */
QMenuBar {
    background-color: #2b2b2b;
    color: #d4d4d4;
}
QMenuBar::item {
    padding: 3px 8px;
}
QMenuBar::item:selected {
    background-color: #3c3c3c;
    color: #d4d4d4;
}
QMenuBar::item:pressed {
    background-color: #1e1e1e;
}

/* 菜单 */
QMenu {
    background-color: #3c3c3c;
    color: #d4d4d4;
    border: 1px solid #555;
    border-radius: 4px;
}
QMenu::item {
    padding: 5px 20px;
}
QMenu::item:selected {
    background-color: #007acc;
    color: white;
}
QMenu::separator {
    height: 1px;
    background-color: #555;
    margin: 2px 0;
}

/* 消息框 */
QMessageBox {
    background-color: #2b2b2b;
    color: #d4d4d4;
}
QMessageBox QPushButton {
    min-width: 80px;
}
)";

// 浅色主题CSS（完整适配）
const QString LIGHT_THEME_CSS = R"(
/* 主窗口 */
QMainWindow {
    background-color: #f5f5f5;
    color: #000000;
}

/* 分组框 */
QGroupBox {
    border: 1px solid #ccc;
    border-radius: 5px;
    margin-top: 10px;
    padding-top: 10px;
    font-weight: bold;
    color: #000000;
}
QGroupBox::title {
    subcontrol-origin: margin;
    left: 10px;
    padding: 0 5px;
    color: #000000;
}

/* 按钮 */
QPushButton {
    background-color: #f0f0f0;
    color: #000000;
    border: 1px solid #ccc;
    border-radius: 4px;
    padding: 5px 10px;
    min-height: 28px;
}
QPushButton:hover {
    background-color: #e0e0e0;
    border: 1px solid #bbb;
}
QPushButton:pressed {
    background-color: #d0d0d0;
}
QPushButton:disabled {
    background-color: #eeeeee;
    color: #888888;
}
QPushButton#compileButton {
    background-color: #0078d7;
    color: white;
    border: 1px solid #0066cc;
}
QPushButton#compileButton:hover {
    background-color: #0066cc;
}

/* 下拉框 */
QComboBox {
    background-color: white;
    color: #000000;
    border: 1px solid #ccc;
    border-radius: 4px;
    padding: 3px;
    min-width: 120px;
}
QComboBox:hover {
    border: 1px solid #bbb;
}
QComboBox::drop-down {
    border: none;
}
QComboBox::down-arrow {
    image: url(:/icons/arrow_down.png);
    width: 12px;
    height: 12px;
}
QComboBox QAbstractItemView {
    background-color: white;
    color: #000000;
    selection-background-color: #cce8ff;
    border: 1px solid #ccc;
    outline: none;
}

/* 单行输入框 */
QLineEdit {
    background-color: white;
    color: #000000;
    border: 1px solid #ccc;
    border-radius: 4px;
    padding: 5px;
    selection-background-color: #cce8ff;
}
QLineEdit:hover {
    border: 1px solid #bbb;
}
QLineEdit::placeholder {
    color: #888;
}

/* 多行文本框 */
QTextEdit, QPlainTextEdit {
    background-color: white;
    color: #000000;
    border: 1px solid #ccc;
    border-radius: 4px;
    font-family: 'Consolas', 'Monaco', 'Courier New', monospace;
    selection-background-color: #cce8ff;
    outline: none;
}

/* 状态栏 */
QStatusBar {
    background-color: #f0f0f0;
    color: #000000;
    border-top: 1px solid #ccc;
}
QStatusBar QLabel {
    color: #000000;
    padding: 0 5px;
}

/* 标签 */
QLabel {
    color: #000000;
}

/* 菜单栏 */
QMenuBar {
    background-color: #f5f5f5;
    color: #000000;
}
QMenuBar::item {
    padding: 3px 8px;
}
QMenuBar::item:selected {
    background-color: #e0e0e0;
    color: #000000;
}
QMenuBar::item:pressed {
    background-color: #d0d0d0;
}

/* 菜单 */
QMenu {
    background-color: white;
    color: #000000;
    border: 1px solid #ccc;
    border-radius: 4px;
}
QMenu::item {
    padding: 5px 20px;
}
QMenu::item:selected {
    background-color: #cce8ff;
    color: #000000;
}
QMenu::separator {
    height: 1px;
    background-color: #ccc;
    margin: 2px 0;
}

/* 消息框 */
QMessageBox {
    background-color: #f5f5f5;
    color: #000000;
}
QMessageBox QPushButton {
    min-width: 80px;
}
)";

// ==================== MainWindow 构造/析构 ====================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , networkManager(new QNetworkAccessManager(this))
    , compileTimer(new QTimer(this))
    , currentApiUrl(DEFAULT_API_URL)
    , currentLanguage("cpp")
    , compileStartTime(0)
    , currentTheme("light")
{
    // 初始化核心组件
    setupUI();
    setupConnections();
    setupMenuBar();

    // 加载配置和历史
    loadSettings();
    loadCompileHistory();

    // 窗口基础设置
    setWindowTitle(QApplication::applicationDisplayName());
    setMinimumSize(800, 600); // 最小窗口尺寸
    resize(1000, 700);        // 默认窗口尺寸

    // 初始化语言和示例代码
    if (languageCombo) {
        languageCombo->setCurrentText("cpp");
    }
    updateExampleCode();

    // 应用默认主题
    applyTheme(currentTheme);

    // 初始化状态栏
    showStatusMessage("准备就绪", 0);
    if (labelTime) labelTime->setText("耗时: -");
    if (labelAPI) labelAPI->setText("API: " + currentApiUrl);
}

MainWindow::~MainWindow()
{
    // 保存配置和历史
    saveSettings();
}

// ==================== UI 初始化 ====================
void MainWindow::setupUI()
{
    // 中央部件
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 主布局（垂直）
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(8, 8, 8, 8);

    // ========== 工具栏区域 ==========
    QWidget *toolbarWidget = new QWidget(this);
    QHBoxLayout *toolbarLayout = new QHBoxLayout(toolbarWidget);
    toolbarLayout->setContentsMargins(0, 0, 0, 0);
    toolbarLayout->setSpacing(10);

    // 语言选择
    QLabel *languageLabel = new QLabel("代码语言:", toolbarWidget);
    languageCombo = new QComboBox(toolbarWidget);
    QStringList languages = {"cpp", "c", "python", "java", "javascript"};
    languageCombo->addItems(languages);
    languageCombo->setFixedWidth(120);

    // 编译参数
    QLabel *argsLabel = new QLabel("编译参数:", toolbarWidget);
    argsEdit = new QLineEdit(toolbarWidget);
    argsEdit->setPlaceholderText("-std=c++17 -O2");
    argsEdit->setFixedWidth(200);

    // 功能按钮
    compileButton = new QPushButton("▶ 运行", toolbarWidget);
    compileButton->setObjectName("compileButton");
    compileButton->setFixedSize(80, 30);

    btnClearCode = new QPushButton("🗑️ 清空", toolbarWidget);
    btnClearCode->setFixedSize(80, 30);
    btnClearCode->setToolTip("清空代码编辑器 (Ctrl+D)");

    btnFormat = new QPushButton("✨ 格式化", toolbarWidget);
    btnFormat->setFixedSize(80, 30);
    btnFormat->setToolTip("格式化代码 (Ctrl+F)");

    // 工具栏布局填充
    toolbarLayout->addWidget(languageLabel);
    toolbarLayout->addWidget(languageCombo);
    toolbarLayout->addWidget(argsLabel);
    toolbarLayout->addWidget(argsEdit);
    toolbarLayout->addWidget(compileButton);
    toolbarLayout->addWidget(btnClearCode);
    toolbarLayout->addWidget(btnFormat);
    toolbarLayout->addStretch();

    // 关键修复：将工具栏添加到主布局
    mainLayout->addWidget(toolbarWidget);

    // ========== 代码编辑器区域 ==========
    QGroupBox *codeGroup = new QGroupBox("代码编辑器", this);
    QVBoxLayout *codeLayout = new QVBoxLayout(codeGroup);
    codeEditor = new CodeEditor(codeGroup);
    codeLayout->addWidget(codeEditor);
    mainLayout->addWidget(codeGroup, 3); // 占3份高度

    // ========== 输出区域 ==========
    QGroupBox *outputGroup = new QGroupBox("输出结果", this);
    QVBoxLayout *outputLayout = new QVBoxLayout(outputGroup);
    outputEdit = new QTextEdit(outputGroup);
    outputEdit->setReadOnly(true);
    outputEdit->setFont(QFont("Consolas", 10));
    outputLayout->addWidget(outputEdit);
    mainLayout->addWidget(outputGroup, 2); // 占2份高度

    // ========== 状态栏 ==========
    QStatusBar *statusBar = new QStatusBar(this);
    setStatusBar(statusBar);
    statusBar->setSizeGripEnabled(true); // 启用右下角调整大小

    // 状态栏组件
    statusLabel = new QLabel("准备就绪", statusBar);
    labelTime = new QLabel("耗时: -", statusBar);
    labelAPI = new QLabel("API: " + currentApiUrl, statusBar);
    historyLabel = new QLabel("历史: 0次", statusBar);

    // 添加到状态栏
    statusBar->addWidget(statusLabel);
    statusBar->addWidget(historyLabel);
    statusBar->addPermanentWidget(labelTime);
    statusBar->addPermanentWidget(labelAPI);
}

// ==================== 信号槽连接 ====================
void MainWindow::setupConnections()
{
    // 语言切换
    connect(languageCombo, &QComboBox::currentTextChanged,
            this, &MainWindow::onLanguageChanged);

    // 按钮点击
    connect(compileButton, &QPushButton::clicked,
            this, &MainWindow::on_compileButton_clicked);
    connect(btnClearCode, &QPushButton::clicked,
            this, &MainWindow::on_btnClearCode_clicked);
    connect(btnFormat, &QPushButton::clicked,
            this, &MainWindow::on_btnFormat_clicked);

    // 网络请求完成
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &MainWindow::onCompileFinished);

    // 编译计时器
    connect(compileTimer, &QTimer::timeout,
            this, &MainWindow::updateCompileTime);

    // 快捷键设置
    compileButton->setShortcut(Qt::Key_F5);          // F5 运行
    btnClearCode->setShortcut(Qt::CTRL | Qt::Key_D); // Ctrl+D 清空
    btnFormat->setShortcut(Qt::CTRL | Qt::Key_F);    // Ctrl+F 格式化

    // 全局快捷键
    QShortcut *saveShortcut = new QShortcut(QKeySequence::Save, this);
    connect(saveShortcut, &QShortcut::activated, this, &MainWindow::on_actionSave_triggered);

    QShortcut *openShortcut = new QShortcut(QKeySequence::Open, this);
    connect(openShortcut, &QShortcut::activated, this, &MainWindow::on_actionOpen_triggered);
}

// ==================== 菜单栏初始化 ====================
void MainWindow::setupMenuBar()
{
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    // ========== 文件菜单 ==========
    QMenu *fileMenu = menuBar->addMenu("文件(&F)");
    QAction *newAction = fileMenu->addAction("新建(&N)");
    QAction *openAction = fileMenu->addAction("打开(&O)...");
    QAction *saveAction = fileMenu->addAction("保存(&S)...");
    fileMenu->addSeparator();
    QAction *exitAction = fileMenu->addAction("退出(&X)");

    // 文件菜单图标（简化版，无资源文件时仅文字）
    newAction->setShortcut(QKeySequence::New);
    openAction->setShortcut(QKeySequence::Open);
    saveAction->setShortcut(QKeySequence::Save);
    exitAction->setShortcut(Qt::ALT | Qt::Key_F4);

    // ========== 设置菜单 ==========
    QMenu *settingsMenu = menuBar->addMenu("设置(&S)");
    QAction *apiConfigAction = settingsMenu->addAction("API配置(&A)");
    QAction *themeAction = settingsMenu->addAction("主题(&T)");

    // ========== 帮助菜单 ==========
    QMenu *helpMenu = menuBar->addMenu("帮助(&H)");
    QAction *aboutAction = helpMenu->addAction("关于(&A)");

    // ========== 菜单槽函数连接 ==========
    connect(newAction, &QAction::triggered, this, [this]() {
        codeEditor->clear();
        outputEdit->clear();
        showStatusMessage("已新建空白代码", 3000);
    });

    connect(openAction, &QAction::triggered, this, &MainWindow::on_actionOpen_triggered);
    connect(saveAction, &QAction::triggered, this, &MainWindow::on_actionSave_triggered);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
    connect(apiConfigAction, &QAction::triggered, this, &MainWindow::on_actionAPI_Config_triggered);
    connect(themeAction, &QAction::triggered, this, &MainWindow::on_actionTheme_triggered);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::on_actionAbout_triggered);
}

// ==================== 核心功能实现 ====================
// 语言切换处理
void MainWindow::onLanguageChanged(const QString &text)
{
    currentLanguage = text;
    if (codeEditor) {
        codeEditor->setLanguage(text);
    }
    updateExampleCode();
    showStatusMessage(QString("已切换到 %1 语言").arg(text), 2000);
}

// 更新示例代码
void MainWindow::updateExampleCode()
{
    if (!codeEditor) return;

    QString code;
    if (currentLanguage == "cpp") {
        code = R"(#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    cout << "=== C++ 示例代码 ===" << endl;

    // 斐波那契数列生成
    vector<int> fib = {0, 1};
    for (int i = 2; i < 10; ++i) {
        fib.push_back(fib[i-1] + fib[i-2]);
    }

    cout << "斐波那契数列(前10项): ";
    for (int num : fib) {
        cout << num << " ";
    }
    cout << endl;

    // 计算1-5的平方
    cout << "1-5的平方: ";
    for (int i = 1; i <= 5; ++i) {
        cout << i*i << " ";
    }
    cout << endl;

    return 0;
})";
        argsEdit->setText("-std=c++17 -O2");
    } else if (currentLanguage == "c") {
        code = R"(#include <stdio.h>

int main() {
    printf("=== C 示例代码 ===\n");

    // 斐波那契数列生成
    int fib[10];
    fib[0] = 0;
    fib[1] = 1;

    for (int i = 2; i < 10; ++i) {
        fib[i] = fib[i-1] + fib[i-2];
    }

    printf("斐波那契数列(前10项): ");
    for (int i = 0; i < 10; ++i) {
        printf("%d ", fib[i]);
    }
    printf("\n");

    // 计算1-5的平方
    printf("1-5的平方: ");
    for (int i = 1; i <= 5; ++i) {
        printf("%d ", i*i);
    }
    printf("\n");

    return 0;
})";
        argsEdit->setText("-std=c11 -O2");
    } else if (currentLanguage == "python") {
        code = R"(# -*- coding: utf-8 -*-
print("=== Python 示例代码 ===")

# 斐波那契数列生成
def fibonacci(n):
    fib = [0, 1]
    for i in range(2, n):
        fib.append(fib[i-1] + fib[i-2])
    return fib

fib = fibonacci(10)
print(f"斐波那契数列(前10项): {fib}")

# 计算1-5的平方
squares = [x*x for x in range(1, 6)]
print(f"1-5的平方: {squares}")
)";
        argsEdit->setText("-O");
    } else if (currentLanguage == "java") {
        code = R"(public class Main {
    public static void main(String[] args) {
        System.out.println("=== Java 示例代码 ===");

        // 斐波那契数列生成
        int[] fib = new int[10];
        fib[0] = 0;
        fib[1] = 1;

        for (int i = 2; i < 10; ++i) {
            fib[i] = fib[i-1] + fib[i-2];
        }

        System.out.print("斐波那契数列(前10项): ");
        for (int num : fib) {
            System.out.print(num + " ");
        }
        System.out.println();

        // 计算1-5的平方
        System.out.print("1-5的平方: ");
        for (int i = 1; i <= 5; ++i) {
            System.out.print(i*i + " ");
        }
        System.out.println();
    }
})";
        argsEdit->clear();
    } else if (currentLanguage == "javascript") {
        code = R"(// JavaScript 示例代码
console.log("=== JavaScript 示例代码 ===");

// 斐波那契数列生成
function fibonacci(n) {
    let fib = [0, 1];
    for (let i = 2; i < n; ++i) {
        fib.push(fib[i-1] + fib[i-2]);
    }
    return fib;
}

const fib = fibonacci(10);
console.log(`斐波那契数列(前10项): ${fib.join(' ')}`);

// 计算1-5的平方
const squares = [1, 2, 3, 4, 5].map(x => x*x);
console.log(`1-5的平方: ${squares.join(' ')}`);
)";
        argsEdit->clear();
    }

    // 设置示例代码
    codeEditor->setPlainText(code);
}

// 编译运行按钮点击
void MainWindow::on_compileButton_clicked()
{
    // 空指针全量检查
    if (!codeEditor || !compileButton || !languageCombo || !argsEdit || !outputEdit || !statusLabel || !labelTime) {
        QMessageBox::critical(this, "错误", "UI组件初始化失败，请重启程序！");
        return;
    }

    // 获取代码内容
    QString code = codeEditor->toPlainText().trimmed();
    if (code.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入代码后再运行！");
        return;
    }

    // 禁用按钮 + 加载状态
    compileButton->setEnabled(false);
    compileButton->setText("编译中...");
    compileButton->setCursor(Qt::BusyCursor);
    this->setCursor(Qt::BusyCursor);

    // 获取编译参数
    QString language = languageCombo->currentText();
    QString args = argsEdit->text().trimmed();

    // 更新状态
    showStatusMessage("正在连接云端编译器...", 0);
    labelTime->setText("耗时: -");
    outputEdit->clear();

    // 启动计时器
    compileStartTime = QDateTime::currentMSecsSinceEpoch();
    compileTimer->start(100); // 每100ms更新一次耗时

    // 构建请求JSON
    QJsonObject requestObj;
    requestObj["language"] = language;
    requestObj["code"] = code;
    requestObj["stdin"] = "";
    if (!args.isEmpty()) {
        requestObj["args"] = args;
    }

    // 发送网络请求
    QJsonDocument doc(requestObj);
    QByteArray requestData = doc.toJson(QJsonDocument::Compact);

    QNetworkRequest request;
    request.setUrl(QUrl(currentApiUrl));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setHeader(QNetworkRequest::UserAgentHeader, "CloudCompile-QtClient/2.0");
    request.setTransferTimeout(NETWORK_TIMEOUT);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    // 调试信息
    qDebug() << "[编译请求]" << "语言:" << language << "API:" << currentApiUrl << "代码长度:" << code.length();
    networkManager->post(request, requestData);
}

// 编译请求完成处理
void MainWindow::onCompileFinished(QNetworkReply *reply)
{
    // 空指针保护
    if (!reply) return;

    // 恢复UI状态
    compileTimer->stop();
    if (compileButton) {
        compileButton->setEnabled(true);
        compileButton->setText("▶ 运行");
        compileButton->setCursor(Qt::ArrowCursor);
    }
    this->setCursor(Qt::ArrowCursor);

    // 计算耗时
    qint64 compileTime = QDateTime::currentMSecsSinceEpoch() - compileStartTime;
    if (labelTime) {
        labelTime->setText(QString("耗时: %1 ms").arg(QString::number(compileTime)));
    }

    // 处理网络错误
    if (reply->error() != QNetworkReply::NoError) {
        QString errorText = QString(
                                "❌ 请求失败\n"
                                "错误类型: %1\n"
                                "错误描述: %2\n"
                                "请求URL: %3\n\n"
                                "排查建议:\n"
                                "1. 检查网络连接是否正常\n"
                                "2. 验证API地址是否可访问\n"
                                "3. 确认服务器是否正常运行"
                                ).arg(reply->error()).arg(reply->errorString()).arg(currentApiUrl);

        outputEdit->setPlainText(errorText);
        showStatusMessage("请求失败", 5000);
        reply->deleteLater();
        return;
    }

    // 解析响应数据
    QByteArray responseData = reply->readAll();
    reply->deleteLater();

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData, &parseError);

    // JSON解析错误处理
    if (parseError.error != QJsonParseError::NoError) {
        QString errorText = QString(
                                "❌ 响应解析失败\n"
                                "错误: %1 (位置: %2)\n\n"
                                "原始响应:\n%3"
                                ).arg(parseError.errorString()).arg(parseError.offset).arg(QString(responseData));

        outputEdit->setPlainText(errorText);
        showStatusMessage("响应格式错误", 5000);
        return;
    }

    // 验证响应格式
    if (!jsonDoc.isObject()) {
        outputEdit->setPlainText("❌ 服务器返回数据格式错误！");
        showStatusMessage("数据格式错误", 5000);
        return;
    }

    // 格式化输出结果
    QJsonObject responseObj = jsonDoc.object();
    bool success = responseObj.value("success").toBool(false);
    QString output;

    // 头部信息
    output = success ? "✅ 编译运行成功\n" : "❌ 编译运行失败\n";
    output += "════════════════════════════════════════\n";
    output += QString("语言: %1\n").arg(responseObj.value("language").toString());
    output += QString("本地耗时: %1 ms\n").arg(QString::number(compileTime));
    if (responseObj.contains("timeMs")) {
        output += QString("服务器耗时: %1 ms\n").arg(responseObj.value("timeMs").toInt());
    }
    output += "════════════════════════════════════════\n";

    // 标准输出
    QString stdoutText = responseObj.value("stdout").toString().trimmed();
    if (!stdoutText.isEmpty()) {
        output += "标准输出:\n" + stdoutText + "\n";
        output += "════════════════════════════════════════\n";
    }

    // 标准错误
    QString stderrText = responseObj.value("stderr").toString().trimmed();
    if (!stderrText.isEmpty()) {
        output += "标准错误:\n" + stderrText + "\n";
        output += "════════════════════════════════════════\n";
    }

    // 错误信息
    QString errorText = responseObj.value("error").toString().trimmed();
    if (!errorText.isEmpty()) {
        output += "错误信息:\n" + errorText + "\n";
        output += "════════════════════════════════════════\n";
    }

    // 原始响应（调试用）
    output += "原始响应:\n" + jsonDoc.toJson(QJsonDocument::Indented);

    // 显示输出
    outputEdit->setPlainText(output);
    showStatusMessage(success ? "编译成功" : "编译失败", 5000);

    // 保存编译历史
    saveCompileHistory(languageCombo->currentText(), compileTime);
}

// 清空代码按钮点击
void MainWindow::on_btnClearCode_clicked()
{
    if (codeEditor) {
        codeEditor->clear();
        showStatusMessage("代码已清空", 2000);
    }
}

// 格式化代码按钮点击
void MainWindow::on_btnFormat_clicked()
{
    formatCode(currentLanguage);
    showStatusMessage("代码已格式化", 2000);
}

// 格式化代码核心逻辑
void MainWindow::formatCode(const QString &language)
{
    if (!codeEditor) return;

    QString code = codeEditor->toPlainText();
    if (code.trimmed().isEmpty()) {
        return;
    }

    // 基础格式化逻辑（按语言适配）
    QStringList lines = code.split("\n");
    QString formattedCode;
    int indentLevel = 0;
    const QString indent = "    "; // 4个空格缩进

    for (const auto &line : lines) {
        QString trimmedLine = line.trimmed();
        if (trimmedLine.isEmpty()) {
            formattedCode += "\n";
            continue;
        }

        // 减少缩进（根据语言调整）
        if ((language == "cpp" || language == "c" || language == "java" || language == "javascript") &&
            (trimmedLine.startsWith("}") || trimmedLine.endsWith("}") ||
             trimmedLine.startsWith(")") || trimmedLine.endsWith(")"))) {
            indentLevel = qMax(0, indentLevel - 1);
        } else if (language == "python" && trimmedLine.endsWith(":")) {
            // Python特殊处理（冒号后增加缩进）
            formattedCode += indent.repeated(indentLevel) + trimmedLine + "\n";
            indentLevel++;
            continue;
        }

        // 添加缩进
        formattedCode += indent.repeated(indentLevel) + trimmedLine + "\n";

        // 增加缩进
        if ((language == "cpp" || language == "c" || language == "java" || language == "javascript") &&
            (trimmedLine.endsWith("{") || trimmedLine.endsWith("(") || trimmedLine.endsWith(":"))) {
            indentLevel++;
        }
    }

    // 设置格式化后的代码
    codeEditor->setPlainText(formattedCode.trimmed());
    codeEditor->setFocus(); // 聚焦编辑器
}

// 更新编译耗时显示
void MainWindow::updateCompileTime()
{
    if (!labelTime) return;

    qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - compileStartTime;
    labelTime->setText(QString("耗时: %1 ms").arg(QString::number(elapsed)));
}

// ==================== 菜单功能实现 ====================
// API配置
void MainWindow::on_actionAPI_Config_triggered()
{
    bool ok;
    QString newApiUrl = QInputDialog::getText(
        this, "API配置", "请输入云端编译API地址:",
        QLineEdit::Normal, currentApiUrl, &ok
        );

    if (ok && !newApiUrl.isEmpty() && newApiUrl != currentApiUrl) {
        currentApiUrl = newApiUrl;
        saveSettings();
        if (labelAPI) {
            labelAPI->setText("API: " + currentApiUrl);
        }
        showStatusMessage("API地址已更新", 3000);
    }
}

// 主题切换
void MainWindow::on_actionTheme_triggered()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("主题设置");
    msgBox.setText("请选择界面主题:");

    QPushButton *lightBtn = msgBox.addButton("浅色主题", QMessageBox::ActionRole);
    QPushButton *darkBtn = msgBox.addButton("深色主题", QMessageBox::ActionRole);
    msgBox.addButton("取消", QMessageBox::RejectRole);

    // 默认选中当前主题
    if (currentTheme == "light") {
        msgBox.setDefaultButton(lightBtn);
    } else {
        msgBox.setDefaultButton(darkBtn);
    }

    msgBox.exec();

    // 应用选中的主题
    if (msgBox.clickedButton() == lightBtn) {
        applyTheme("light");
        showStatusMessage("已切换到浅色主题", 2000);
    } else if (msgBox.clickedButton() == darkBtn) {
        applyTheme("dark");
        showStatusMessage("已切换到深色主题", 2000);
    }
}

// 关于窗口
void MainWindow::on_actionAbout_triggered()
{
    QString aboutText = QString(
                            "<h2>%1</h2>"
                            "<p>版本: %2</p>"
                            "<p>当前API地址: %3</p>"
                            "<p>支持语言: C/C++、Python、Java、JavaScript</p>"
                            "<hr>"
                            "<p>功能特性:</p>"
                            "<ul>"
                            "<li>多语言代码云端编译运行</li>"
                            "<li>语法高亮 + 代码格式化</li>"
                            "<li>深浅色主题切换</li>"
                            "<li>编译历史记录</li>"
                            "<li>自定义API地址</li>"
                            "</ul>"
                            "<p>© 2025 CloudCompile 版权所有</p>"
                            ).arg(QApplication::applicationDisplayName())
                            .arg(QApplication::applicationVersion())
                            .arg(currentApiUrl);

    QMessageBox::about(this, "关于", aboutText);
}

// 打开文件
void MainWindow::on_actionOpen_triggered()
{
    QString filePath = QFileDialog::getOpenFileName(
        this, "打开代码文件", "",
        "所有文件 (*.*);;C/C++文件 (*.c *.cpp *.h);;Python文件 (*.py);;Java文件 (*.java);;JS文件 (*.js)"
        );

    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "错误", "无法打开文件: " + file.errorString());
        return;
    }

    // 读取文件内容
    QTextStream in(&file);
    QString code = in.readAll();
    file.close();

    // 设置到编辑器
    codeEditor->setPlainText(code);
    showStatusMessage(QString("已打开文件: %1").arg(filePath), 3000);
}

// 保存文件
void MainWindow::on_actionSave_triggered()
{
    QString filePath = QFileDialog::getSaveFileName(
        this, "保存代码文件", "",
        "所有文件 (*.*);;C/C++文件 (*.c *.cpp);;Python文件 (*.py);;Java文件 (*.java);;JS文件 (*.js)"
        );

    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "错误", "无法保存文件: " + file.errorString());
        return;
    }

    // 写入文件
    QTextStream out(&file);
    out << codeEditor->toPlainText();
    file.close();

    showStatusMessage(QString("文件已保存: %1").arg(filePath), 3000);
}

// ==================== 配置与历史管理 ====================
// 加载应用配置
void MainWindow::loadSettings()
{
    QSettings settings("CloudCompile", "QtClient");
    currentApiUrl = settings.value("apiUrl", DEFAULT_API_URL).toString();
    currentTheme = settings.value("theme", "light").toString();
}

// 保存应用配置
void MainWindow::saveSettings()
{
    QSettings settings("CloudCompile", "QtClient");
    settings.setValue("apiUrl", currentApiUrl);
    settings.setValue("theme", currentTheme);
}

// 加载编译历史
void MainWindow::loadCompileHistory()
{
    QSettings settings("CloudCompile", "QtClient");
    compileHistory = settings.value("compileHistory").toStringList();
    if (historyLabel) {
        historyLabel->setText(QString("历史: %1次").arg(QString::number(compileHistory.count())));
    }
}

// 保存编译历史（修复arg参数类型不匹配问题）
void MainWindow::saveCompileHistory(const QString &language, qint64 compileTime)
{
    QString record = QString("[%1] %2 - 耗时%3ms")
                         .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"))
                         .arg(language)
                         .arg(QString::number(compileTime));

    compileHistory.prepend(record); // 最新的在前面
    if (compileHistory.count() > MAX_COMPILE_HISTORY) {
        compileHistory.removeLast(); // 最多保留10条
    }

    // 保存到配置
    QSettings settings("CloudCompile", "QtClient");
    settings.setValue("compileHistory", compileHistory);

    // 更新状态栏
    if (historyLabel) {
        historyLabel->setText(QString("历史: %1次").arg(QString::number(compileHistory.count())));
    }
}

// 应用主题
void MainWindow::applyTheme(const QString &themeName)
{
    currentTheme = themeName;

    if (themeName == "dark") {
        this->setStyleSheet(DARK_THEME_CSS);
        // 编辑器背景适配深色主题
        if (codeEditor) {
            QPalette pal = codeEditor->palette();
            pal.setColor(QPalette::Base, QColor(30, 30, 30)); // 编辑器背景
            pal.setColor(QPalette::Text, QColor(212, 212, 212)); // 文字颜色
            codeEditor->setPalette(pal);
        }
    } else {
        this->setStyleSheet(LIGHT_THEME_CSS);
        if (codeEditor) {
            QPalette pal = codeEditor->palette();
            pal.setColor(QPalette::Base, Qt::white);
            pal.setColor(QPalette::Text, Qt::black);
            codeEditor->setPalette(pal);
        }
    }

    // 保存主题设置
    QSettings settings("CloudCompile", "QtClient");
    settings.setValue("theme", themeName);
}

// 显示状态栏消息
void MainWindow::showStatusMessage(const QString &msg, int timeout)
{
    if (statusLabel) {
        statusLabel->setText(msg);
        if (timeout > 0) {
            QTimer::singleShot(timeout, this, [this]() {
                if (statusLabel) {
                    statusLabel->setText("准备就绪");
                }
            });
        }
    }
}
