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


bool estValide(int lignePos, int colPos, unsigned nbLignes, unsigned nbColonnes) {
    return (lignePos > 0 && lignePos < static_cast<int>(nbLignes) - 1 &&
            colPos > 0 && colPos < static_cast<int>(nbColonnes) - 1);
}

void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes,
                       position & positionJoueur, position & posDrapeau) {
    labyrinthe.assign(nbLignes, ligne(nbColonnes, kMur));

    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    const int deltaLigne[4] = {-2, 2, 0, 0};
    const int deltaCol[4]   = {0, 0, -2, 2};

    // Départ en ligne 1, colonne 1
    position depart = {1, 1};
    labyrinthe[depart.abscisse][depart.ordonnee] = kVide;

    std::stack<position> pile;
    pile.push(depart);

    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleLigne = static_cast<int>(actuelle.abscisse) + deltaLigne[dir];
            int nouvelleCol   = static_cast<int>(actuelle.ordonnee) + deltaCol[dir];

            if (estValide(nouvelleLigne, nouvelleCol, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleLigne][nouvelleCol] == kMur) {

                unsigned murLigne = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaLigne[dir] / 2);
                unsigned murCol   = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaCol[dir] / 2);

                labyrinthe[murLigne][murCol] = kVide;

                position suivante = {
                    static_cast<unsigned>(nouvelleLigne),
                    static_cast<unsigned>(nouvelleCol)
                };
                labyrinthe[suivante.abscisse][suivante.ordonnee] = kVide;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        if (!aAvance) {
            pile.pop();
        }
    }

    // Placement et sauvegarde de la position du joueur
    positionJoueur.abscisse = 0;
    positionJoueur.ordonnee = 1;
    labyrinthe[positionJoueur.abscisse][positionJoueur.ordonnee] = kSymboleJoueur1;

    // Placement et sauvegarde de la position de sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == kVide) {
            posDrapeau.abscisse = nbLignes - 1;
            posDrapeau.ordonnee = static_cast<unsigned>(col);
            labyrinthe[posDrapeau.abscisse][posDrapeau.ordonnee] = kSymboleArrivee;
            break;
        }
    }
}
