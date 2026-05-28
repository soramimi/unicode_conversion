TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

LIBS += -lgtest

SOURCES += \
        ../tests/unicode_conversion_test.cpp \
        ../src/unicode_conversion.cpp

HEADERS += \
    ../src/unicode_conversion.h
