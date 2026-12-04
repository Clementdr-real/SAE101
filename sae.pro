TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        main.cpp \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        chemin.cpp \
        scores.cpp \

HEADERS += \
        type.h \
        constantes.h \