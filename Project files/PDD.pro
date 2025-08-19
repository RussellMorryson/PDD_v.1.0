QT       += core gui

VERSION = 1.0

greaterThan(QT_MAJOR_VERSION, 5): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    db_connection.cpp \
    log_result.cpp \
    log_version.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    db_connection.h \
    log_result.h \
    log_version.h \
    mainwindow.h

FORMS += \
    db_connection.ui \
    log_result.ui \
    log_version.ui \
    mainwindow.ui

INCLUDEPATH += \
    "C:/Program Files/PostgreSQL/15/include"
    #../../../../../PostgreSQL/15/include # не работает

LIBS += \
    -L"C:/Program Files/PostgreSQL/15/lib" -lpq
    #-L/../../../../../PostgreSQL/15/lib -lpq # не работает

# Default rules for deployment.
#qnx: target.path = /tmp/$${TARGET}/bin
#else: unix:!android: target.path = /opt/$${TARGET}/bin
#!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    reso.qrc
