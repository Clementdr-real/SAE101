#include <iostream>
#include "type.h"
#include "labyrinthe.h"
#include "constantes.h"
#include "labyrinthe.h"

char getch();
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

    cout << "1 : labyrinthe aleatoire" << endl;
    cout << "2 : niveau depuis un fichier" << endl;
    char choix = getch();

    if (choix == kChoixAleatoire)
    {
        genererLabyrinthe(grille, 15, 50, positionJoueur, posDrapeau);
    }
    else if (choix == kChoixFichier)
    {
        if (!initJeuFichier("niveau1.yaml", grille, positionJoueur, posDrapeau))
        {
            cout << "Erreur : impossible de charger le niveau." << endl;
            return 1;
        }
    }
    else
    {
        cout << "Choix invalide." << endl;
        return 1;
    }
        while(aGagne(positionJoueur,posDrapeau)==false) {
            bougeJeton(grille, deplacement, positionJoueur, coups);
        }
        afficheResult(grille,coups);
        return 0;
}
