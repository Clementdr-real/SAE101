TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt
QMAKE_CXXFLAGS += -Wall -Wextra -pedantic
SOURCES += \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        main.cpp \
        scores.cpp

HEADERS += \
    affichage.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    scores.h \
    type.h

DISTFILES += \
    config.yaml \
    leaderboards/scores1.yaml \
    leaderboards/scores2.yaml \
    leaderboards/scores3.yaml \
    leaderboards/scores4.yaml \
    leaderboards/scores5.yaml \
    levels/level1.yaml \
    levels/level2.yaml \
    levels/level3.yaml \
    levels/level4.yaml \
    levels/level5.yaml
