QT       += serialport
QT       += core gui

FORMS += \
    dialog.ui

CONFIG += c++17

HEADERS += \
    dialog.h

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

SOURCES += \
    main.cpp \
    dialog.cpp


qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
