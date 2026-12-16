#ifndef TYPE_H
#define TYPE_H

#include <vector>
#include "constantes.h"


using namespace std;

typedef vector <char> ligne;
typedef vector <ligne> matrice2D;
struct position {
    unsigned abscisse; // Représente la LIGNE
    unsigned ordonnee; // Représente la COLONNE
};

struct parametres {
    char toucheHaut   = kToucheHautDefaut;   // ex: 'z'
    char toucheBas    = kToucheBasDefaut;    // ex: 's'
    char toucheGauche = kToucheGaucheDefaut; // ex: 'a'
    char toucheDroite = kToucheDroiteDefaut; // ex: 'e'

    char symboleJoueur  = kSymboleJoueur1;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kVide;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;
};

struct score {
    string pseudo;
    unsigned nbCoups;
    string niveau; // ex: "niveau1.yaml" ou "Aleatoire 11x11"
};

#endif // TYPE_H
