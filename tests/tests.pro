QT += testlib widgets
CONFIG += c++14

INCLUDEPATH += $$PWD/..

SOURCES += \
    test_settingpage.cpp \
    $$PWD/../settingpage.cpp

HEADERS += \
    $$PWD/../settingpage.h

FORMS += \
    $$PWD/../settingpage.ui

TARGET = test_settingpage
