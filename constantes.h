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
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#';

const char kToucheHautDefaut   = 'z';
const char kToucheBasDefaut    = 's';
const char kToucheGaucheDefaut = 'q';
const char kToucheDroiteDefaut = 'd';

const map<string, char> kConfigDefaut = {
    {"toucheHaut",     kToucheHautDefaut},
    {"toucheBas",      kToucheBasDefaut},
    {"toucheGauche",   kToucheGaucheDefaut},
    {"toucheDroite",   kToucheDroiteDefaut},
    {"symboleJoueur",  kSymboleJoueur1},
    {"symboleDrapeau", kSymboleArrivee},
    {"symboleMur",     kMur},
    {"symboleVide",    kVide}
};

#endif // CONSTANTES_H
