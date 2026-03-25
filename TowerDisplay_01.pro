QT       += core gui printsupport
QT       += network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17


CONFIG(debug,   debug|release): TARGET_DIR = debug
CONFIG(release, debug|release): TARGET_DIR = release

win32-g++: QMAKE_CXXFLAGS += -Wa,-mbig-obj

UI_DIR = GeneratedFiles
MOC_DIR = $${UI_DIR}/$${TARGET_DIR}
INCLUDEPATH += $${UI_DIR}

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    appconfig.cpp \
    main.cpp \
    mainwindow.cpp \
    parametersetdlg.cpp \
    polarscanwidget.cpp \
    qcustomplot.cpp \
    radarcommunicationmodule.cpp \
    slotphase.cpp

HEADERS += \
    appconfig.h \
    common.h \
    mainwindow.h \
    parametersetdlg.h \
    polarscanwidget.h \
    qcustomplot.h \
    radarcommunicationmodule.h \
    slotphase.h \
    struct.h

FORMS += \
    mainwindow.ui \
    parametersetdialog.ui \
    slotphase.ui

nx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
