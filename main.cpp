#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <random>
#include <algorithm>
#include <termios.h>
#include <unistd.h>
using namespace std;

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
