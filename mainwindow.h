#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QTimer>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLineEdit>
#include <QLabel>
#include <QJsonObject>
#include <QSettings>
#include "codeeditor.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 核心功能槽函数
    void on_compileButton_clicked();
    void onCompileFinished(QNetworkReply *reply);
    void on_btnClearCode_clicked();
    void on_btnFormat_clicked();
    void updateCompileTime();
    void onLanguageChanged(const QString &text);

    // 菜单功能槽函数
    void on_actionAPI_Config_triggered();
    void on_actionTheme_triggered();
    void on_actionAbout_triggered();
    void on_actionOpen_triggered();
    void on_actionSave_triggered();

private:
    // 核心业务成员
    QNetworkAccessManager *networkManager = nullptr;
    QTimer *compileTimer = nullptr;
    QString currentApiUrl;
    QString currentLanguage;
    qint64 compileStartTime = 0;
    QStringList compileHistory;       // 编译历史记录
    QString currentTheme = "light";   // 当前主题（light/dark）

    // UI组件指针（全部初始化，避免空指针）
    CodeEditor *codeEditor = nullptr;
    QComboBox *languageCombo = nullptr;
    QLineEdit *argsEdit = nullptr;
    QPushButton *compileButton = nullptr;
    QPushButton *btnClearCode = nullptr;
    QPushButton *btnFormat = nullptr;
    QTextEdit *outputEdit = nullptr;
    QLabel *statusLabel = nullptr;
    QLabel *labelTime = nullptr;
    QLabel *labelAPI = nullptr;
    QLabel *historyLabel = nullptr;

    // 私有方法（按功能分类）
    void setupUI();                  // 初始化UI
    void setupConnections();         // 连接信号槽
    void setupMenuBar();             // 初始化菜单栏
    void updateExampleCode();        // 更新示例代码
    void formatCode(const QString &language); // 格式化代码

    // 配置管理
    void loadSettings();             // 加载应用配置
    void saveSettings();             // 保存应用配置
    void applyTheme(const QString &themeName); // 应用主题

    // 历史记录管理
    void loadCompileHistory();       // 加载编译历史
    void saveCompileHistory(const QString &language, qint64 compileTime); // 保存编译历史

    // 工具方法
    QString formatTime(qint64 ms);   // 格式化时间显示
    void showStatusMessage(const QString &msg, int timeout = 3000); // 显示状态栏消息
};

#endif // MAINWINDOW_H
