TEMPLATE = app
TARGET = SensusMusic
DESTDIR = ../app

CONFIG += qt qml_release sdk_no_debug_info
CONFIG -= debug_and_release

SENSUS_SPA_NO_DEFAULT_MAIN = 1
include($$(SENSUS_SDK)/spa/sensus_spa.pri)

SOURCES += ../src/main.cpp
RESOURCES += SensusMusic.qrc
