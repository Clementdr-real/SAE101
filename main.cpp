#include <iostream>
#include "type.h"
using namespace std;

void bougeJeton (matrice2D & mat, char deplacement, position & pos, const position & posDrapeau, ushort & nbCoup);
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes,position & positionJoueur, position & posDrapeau);

int main()
{
    matrice2D grille;
    position positionJoueur;
    position posDrapeau;
    char deplacement=' ';
    ushort tours = 0;

    genererLabyrinthe(grille, 15, 50, positionJoueur, posDrapeau);
    bougeJeton(grille, deplacement, positionJoueur, posDrapeau, tours);
    return 0;
}
