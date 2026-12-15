TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        main.cpp \
        affichage.cpp \
        labyrinthe.cpp \
        jeu.cpp \
        chemin.cpp \
        scores.cpp \

HEADERS += \
        type.h \
        constantes.h

DISTFILES += \
    levels/niveau1.yaml

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic