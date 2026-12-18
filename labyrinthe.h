#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "type.h"

bool estValide(int lignePos, int colPos, unsigned nbLignes, unsigned nbColonnes);
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & posDrapeau,const parametres & params);
bool initJeuFichier(const std::string & nomFichier, matrice2D & labyrinthe, position & positionJoueur, position & positionDrapeau, parametres & params);
void genererLabyrintheMulti(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & positionJoueur2, position & posDrapeau,const parametres & params);
#endif // LABYRINTHE_H
