#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <random>
#include <algorithm>
#include <termios.h>
#include <unistd.h>
#include <constantes.h>
#include <type.h>
using namespace std;

void clearScreen ();
void couleur ();
void afficheMatrice2D ();
void updateMat();
void bougeJeton ();
bool estValide();
void genererLabyrinthe();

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
