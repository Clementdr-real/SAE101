#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <random>
#include <algorithm>
#include <termios.h>
#include <unistd.h>
#include "type.h"
#include "constantes.h"
using namespace std;

void clearScreen ();
void afficheMatrice2D (const matrice2D & mat);
char getch();

void updateMat(matrice2D & mat, position & positionJoueur, int ordonnee, int abscisse)
{
    if ((abscisse < 0 && positionJoueur.abscisse == 0) ||
        (abscisse > 0 && positionJoueur.abscisse + abscisse >= mat.size()) ||
        (ordonnee < 0 && positionJoueur.ordonnee == 0) ||
        (ordonnee > 0 && positionJoueur.ordonnee + ordonnee >= mat[0].size()))
    {
        return;
    }

    // Blocage si la case est un mur
    if (mat[positionJoueur.abscisse + abscisse][positionJoueur.ordonnee + ordonnee] == kMur)
    {
        return;
    }

    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = kVide;
    positionJoueur.abscisse += abscisse;
    positionJoueur.ordonnee += ordonnee;
    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = kSymboleJoueur1;
}

void bougeJeton (matrice2D & mat, char deplacement, position & pos, const position & posDrapeau, ushort & nbCoup)
{
    while(pos.abscisse != posDrapeau.abscisse || pos.ordonnee != posDrapeau.ordonnee)
    {
        clearScreen();
        afficheMatrice2D(mat);
        cout<<"saisir un deplacement (a z e s) : ";
        deplacement = getch();
        if (deplacement=='z' || deplacement=='Z')
            updateMat(mat,pos,0,-1);
        if (deplacement=='a' || deplacement=='A')
            updateMat(mat,pos,-1,0);
        if (deplacement=='e' || deplacement=='E')
            updateMat(mat,pos,1,0);
        if (deplacement=='s' || deplacement=='S')
            updateMat(mat,pos,0,1);
        nbCoup+=1;
    }
    clearScreen();
    afficheMatrice2D(mat);
    cout <<nbCoup;
}
