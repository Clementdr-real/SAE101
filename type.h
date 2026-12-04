#ifndef TYPE_H
#define TYPE_H
#include <vector>

typedef std::vector <char> ligne;
typedef std::vector <ligne> matrice2D;
struct position {
    unsigned abscisse; // Représente la LIGNE
    unsigned ordonnee; // Représente la COLONNE
};

#endif
