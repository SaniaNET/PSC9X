#-------------------------------------------------
#
# Project created by QtCreator 2011-04-09T15:32:40
#
#-------------------------------------------------

QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
greaterThan(QT_MAJOR_VERSION, 5): QT += core5compat

TARGET = PSC9X
TEMPLATE = app


SOURCES += main.cpp\
    S_FlightSimulatorBMPReader.cpp \
    S_FlightSimulatorTile.cpp \
    S_BuilderThread.cpp \
    S_FormAbout.cpp \
    S_FormMain.cpp \
    S_FormOptions.cpp \
    S_FormAboutSquish.cpp \
    S_Image.cpp \
    S_Util.cpp \
    S_SignalMapperObject.cpp \
    S_ResamplerThread.cpp

HEADERS  += \
    S_FlightSimulatorBMPReader.h \
    S_FlightSimulatorTile.h \
    S_BuilderThread.h \
    S_FormAbout.h \
    S_FormMain.h \
    S_FormOptions.h \
    S_FormAboutSquish.h \
    S_Image.h \
    S_Util.h \
    S_SignalMapperObject.h \
    S_ResamplerThread.h

FORMS    += \
    S_FormAbout.ui \
    S_FormMain.ui \
    S_FormOptions.ui \
    S_FormAboutSquish.ui

TRANSLATIONS = PSC9X_ru.ts

win32: LIBS += -L$$PWD/../../squish/lib/ -lsquish

INCLUDEPATH += $$PWD/../../squish/include
DEPENDPATH += $$PWD/../../squish/include

win32: PRE_TARGETDEPS += $$PWD/../../squish/lib/squish.lib

RESOURCES += \
    PSC9X.qrc

OTHER_FILES += \
    PSC9X_ru.ts

QMAKE_LFLAGS += -static

QTPLUGIN += Qt6::QTiffPlugin
