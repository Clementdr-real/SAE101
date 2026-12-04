#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <random>
#include <algorithm>
#include <termios.h>
#include <unistd.h>
#include "constantes.h"
#include "type.h"
using namespace std;

void clearScreen ();
void couleur (const unsigned & coul);
void afficheMatrice2D (const matrice2D & mat);
void updateMat(matrice2D & mat, position & positionJoueur, int ordonnee, int abscisse);
void bougeJeton (matrice2D & mat, char deplacement, position & pos, const position & posDrapeau, ushort & nbCoup);
bool estValide(int lignePos, int colPos, unsigned nbLignes, unsigned nbColonnes);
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
