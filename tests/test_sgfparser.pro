QT += testlib widgets
CONFIG += c++14
INCLUDEPATH += $$PWD/..

SOURCES += \
    test_sgfparser.cpp \
    $$PWD/../piece.cpp

HEADERS += \
    $$PWD/../sgfparser.h \
    $$PWD/../piece.h

TARGET = test_sgfparser
