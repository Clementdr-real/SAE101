#include <iostream>
#include "type.h"
#include "labyrinthe.h"
using namespace std;

void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup);
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes,position & positionJoueur, position & posDrapeau);
bool aGagne(position & pos, const position & posDrapeau);
void afficheResult(const matrice2D & mat,ushort & nbCoup);

int main()
{
    matrice2D grille;
    position positionJoueur;
    position posDrapeau;
    char deplacement=' ';
    ushort coups = 0;

    initJeuFichier("niveau1.yaml", grille, positionJoueur, posDrapeau);
    while(aGagne(positionJoueur,posDrapeau)==false) {
        bougeJeton(grille, deplacement, positionJoueur, coups);
    }
    afficheResult(grille,coups);
    return 0;
}
