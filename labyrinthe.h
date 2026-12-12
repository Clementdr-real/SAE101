#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include <string>
#include "type.h"

bool initJeuFichier(const std::string & nomFichier, matrice2D & labyrinthe, position & positionJoueur, position & positionDrapeau);
#endif
