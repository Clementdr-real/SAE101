#include <iostream>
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

void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup)
{
        clearScreen();
        afficheMatrice2D(mat);
        cout<<"saisir un deplacement (z q s d) : ";
        deplacement = getch();
        position avant = pos;   // on retient où était le joueur
        if (deplacement=='z' || deplacement=='Z')
            updateMat(mat,pos,0,-1);
        if (deplacement=='q' || deplacement=='Q')
            updateMat(mat,pos,-1,0);
        if (deplacement=='d' || deplacement=='D')
            updateMat(mat,pos,1,0);
        if (deplacement=='s' || deplacement=='S')
            updateMat(mat,pos,0,1);
        if (pos.abscisse != avant.abscisse || pos.ordonnee != avant.ordonnee)
            nbCoup+=1;

}

bool aGagne(position & pos, const position & posDrapeau) {
    if(pos.abscisse == posDrapeau.abscisse && pos.ordonnee == posDrapeau.ordonnee)
        return true;
    else
        return false;
}
