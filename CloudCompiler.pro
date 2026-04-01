# 项目核心配置
QT       += core gui network widgets

# Qt版本兼容
greaterThan(QT_MAJOR_VERSION, 4): QT += core gui network widgets

# 项目名称与类型
TARGET = CloudCompiler
TEMPLATE = app

# UTF-8编码强制生效
CODECFORTR = UTF-8
CODECFORSRC = UTF-8

# Windows平台专属配置（适配MinGW）
win32 {
    # 编译参数优化
    QMAKE_CXXFLAGS += -utf-8       # UTF-8编码
    QMAKE_CXXFLAGS += -Wall        # 显示所有警告
    QMAKE_CXXFLAGS += -O2          # 优化编译（提升运行速度）
    QMAKE_CXXFLAGS += -Wno-deprecated-declarations # 忽略过时API警告

    # C++标准
    CONFIG += c++17                # 升级到C++17（兼容Qt6）

    # 控制台输出（调试用，发布时可注释）
    CONFIG += console

    # 禁用所有资源文件编译（彻底解决resource错误）
    RC_FILE =
}

# 源文件列表
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    codeeditor.cpp

# 头文件列表
HEADERS += \
    mainwindow.h \
    codeeditor.h

# 构建目录配置（避免缓存混乱）
win32 {
    DESTDIR = ./bin                # 输出目录
    OBJECTS_DIR = ./obj            # 中间文件目录
    MOC_DIR = ./moc                # moc生成文件目录
    RCC_DIR = ./rcc                # rcc生成文件目录
}

# 版本信息（Windows）
VERSION = 2.0.0
QMAKE_TARGET_COMPANY = "CloudCompile"
QMAKE_TARGET_PRODUCT = "云端编译系统"
QMAKE_TARGET_DESCRIPTION = "Qt6云端编译客户端（优化版）"
QMAKE_TARGET_COPYRIGHT = "© 2025 CloudCompile"

# Qt6高DPI原生支持（无需manifest）
CONFIG += qt_hidpi_scaling
QT_AUTO_SCREEN_SCALE_FACTOR = 1
