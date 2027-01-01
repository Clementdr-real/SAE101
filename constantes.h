#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <map>
#include <string>

using namespace std;

const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

const char kSymboleJoueur1 = 'X';
const char kSymboleJoueur2 = 'Y';
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#';
const char kGarde          = 'M';

const char kHeal           = '+';
const char kBonus          = '$';

const char kToucheHautDefaut   = 'z';
const char kToucheBasDefaut    = 's';
const char kToucheGaucheDefaut = 'a';
const char kToucheDroiteDefaut = 'e';

const char kToucheHautDefaut2   = 'o';
const char kToucheBasDefaut2    = 'l';
const char kToucheGaucheDefaut2 = 'k';
const char kToucheDroiteDefaut2 = 'm';


const unsigned kDureeCycle = 10;
const unsigned kRayonJour  = 30;
const unsigned kRayonNuit  = 3;
const char     kBrouillard = '?';

const map<string, char> kConfigDefaut = {
    {"toucheHaut",     kToucheHautDefaut},
    {"toucheBas",      kToucheBasDefaut},
    {"toucheGauche",   kToucheGaucheDefaut},
    {"toucheDroite",   kToucheDroiteDefaut},
    {"symboleJoueur",  kSymboleJoueur1},
    {"symboleJoueur2", kSymboleJoueur2},
    {"symboleDrapeau", kSymboleArrivee},
    {"symboleMur",     kMur},
    {"symboleVide",    kVide},
    {"symboleGarde",   kGarde},
    {"toucheHaut2",    kToucheHautDefaut2},
    {"toucheBas2",     kToucheBasDefaut2},
    {"toucheGauche2",  kToucheGaucheDefaut2},
    {"toucheDroite2",  kToucheDroiteDefaut2}
};

#endif // CONSTANTES_H
