#include "mainwindow.h"
#include <QApplication>
#include <QFont>

int main(int argc, char *argv[])
{
    // Qt6高DPI终极配置（原生支持，无需manifest）
    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
    QApplication::setAttribute(Qt::AA_UseStyleSheetPropagationInWidgetStyles);

    QApplication a(argc, argv);

    // 全局字体设置（统一界面字体）
    QFont globalFont("Microsoft YaHei", 9);
    a.setFont(globalFont);

    // 应用程序元信息
    QApplication::setApplicationName("CloudCompiler");
    QApplication::setOrganizationName("CloudCompile");
    QApplication::setApplicationVersion("2.0.0");
    QApplication::setApplicationDisplayName("云端编译系统 v2.0");

    // 主窗口初始化
    MainWindow w;
    w.show();

    return a.exec();
}
