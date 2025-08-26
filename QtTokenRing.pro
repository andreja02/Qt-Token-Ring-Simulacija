QT += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = TokenRingSim
TEMPLATE = app

SOURCES += main.cpp \
           MainWindow.cpp \
           NodeWindow.cpp \
           node.cpp

HEADERS += MainWindow.h \
           NodeWindow.h \
           node.h


