QT       += core gui network sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

ROOT = $$PWD/../..

//指定输出目录
DESTDIR = $$ROOT/BIN    #最终可执行文件输出到bin目录下

#指定编译中间文件的目录（TMP）
OBJECTS_DIR = $$ROOT/TMP/client/obj
MOC_DIR = $$ROOT/TMP/client/moc
UI_DIR = $$ROOT/TMP/client/ui

INCLUDEPATH += $$ROOT/INCLUDE

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    clientmainwindow.cpp

HEADERS += \
    clientmainwindow.h

FORMS += \
    clientmainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
