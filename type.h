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

    char toucheHaut2   = kToucheHautDefaut2;   // ex: 'z'
    char toucheBas2    = kToucheBasDefaut2;    // ex: 's'
    char toucheGauche2 = kToucheGaucheDefaut2; // ex: 'a'
    char toucheDroite2 = kToucheDroiteDefaut2; // ex: 'e'

    char symboleJoueur  = kSymboleJoueur1;
    char symboleJoueur2 = kSymboleJoueur2;
    char symboleDrapeau = kSymboleArrivee;
    char symboleMur     = kMur;
    char symboleVide    = kVide;
    char symboleGarde   = kGarde;

    unsigned dureeCycle      = kDureeCycle;
    unsigned tailleRayonJour = kRayonJour;
    unsigned tailleRayonNuit = kRayonNuit;
    char symboleBrouillard   = kBrouillard;

    char symboleHeal    = kHeal;
    char symboleBonus    = kBonus;

    unsigned couleurJoueur  = kRouge;
    unsigned couleurDrapeau = kBleu;
    unsigned couleurMur     = kMagenta;
    unsigned couleurHeal    = kVert;
    unsigned couleurBonus   = kJaune;
    unsigned couleurGarde   = kCyan;
    unsigned couleurHeart   = kRouge;

};

struct score {
    string pseudo;
    unsigned nbCoups;
    string niveau; // de forme "niveau1.yaml"
};

struct players{
    ushort J1coups;
    ushort J1malus;
    ushort J1lives;
    ushort J1score;
    ushort J2coups;
    ushort J2malus;
    ushort J2lives;
    ushort J2score;
};

struct cycleJourNuit
{
    bool estJour = true;
    unsigned nbTours = 0;
};


#endif // TYPE_H
