#-------------------------------------------------
#
# Project created by QtCreator 2011-04-09T15:32:40
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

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
#win32: LIBS += -L$$PWD/../../Boost/lib/ -lboost_regex-mgw48-mt-s-1_54

INCLUDEPATH += $$PWD/../../squish/include
DEPENDPATH += $$PWD/../../squish/include

#INCLUDEPATH += $$PWD/../../Boost/include/boost-1_54
#DEPENDPATH += $$PWD/../../Boost/include/boost-1_54

win32: PRE_TARGETDEPS += $$PWD/../../squish/lib/squish.lib
#win32: PRE_TARGETDEPS += $$PWD/../../Boost/lib/libboost_regex-mgw48-mt-s-1_54.a

RESOURCES += \
    PSC9X.qrc

OTHER_FILES += \
    PSC9X_ru.ts

QMAKE_LFLAGS += -static

QTPLUGIN += qtiff

#win32: LIBS += -L$$PWD/../../Qt_5.2_Static/plugins/imageformats -lqtiff
