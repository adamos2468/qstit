# Line navigation tests: builds Qstit's own sources (all but main.cpp) into a
# QtTest program. Run without a display:
#     qmake6 && make && QT_QPA_PLATFORM=offscreen make check

TARGET = navigation
QT += widgets testlib
CONFIG += testcase c++17

MOC_DIR = ./tmp
OBJECTS_DIR = ./tmp
RCC_DIR = ./tmp

SRC = ../../src
INCLUDEPATH += $$SRC

HEADERS += $$SRC/QSTit_diaButt.h \
           $$SRC/QSTit_diaGrid.h \
           $$SRC/QSTit_diaSkin.h \
           $$SRC/QSTit_fadShow.h \
           $$SRC/QSTit_winMain.h
SOURCES += navigation.cpp \
           $$SRC/QSTit_diaButt.cpp \
           $$SRC/QSTit_diaGrid.cpp \
           $$SRC/QSTit_diaSkin.cpp \
           $$SRC/QSTit_fadShow.cpp \
           $$SRC/QSTit_winMain.cpp
RESOURCES += $$SRC/QSTit.qrc
