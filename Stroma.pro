#-------------------------------------------------
#
# Project created by QtCreator 2011-03-05T14:03:16
#
#-------------------------------------------------

QT       += core gui network dbus

TARGET = Stroma
TEMPLATE = app


SOURCES += main.cpp stroma.cpp

HEADERS  += stroma.h

FORMS    += stroma.ui

#OFono-specific headers

INCLUDEPATH += /usr/local/include/ofono
