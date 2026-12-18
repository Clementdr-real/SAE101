#ifndef JEU_H
#define JEU_H

#include <string>
#include <map>
#include "type.h"
using namespace std;

map<string, char> chargerConfigYAML(const string & nomFichier,const map<string, char> & configDefaut);
void updateMat(matrice2D & mat, position & positionJoueur,const position & posDrapeau, int ordonnee, int abscisse, const parametres & params);
void bougeJeton (matrice2D & mat, char deplacement, position & pos, const position & posDrapeau, ushort & nbCoup, const parametres & params);
void bougeJetonMulti (matrice2D & mat, char deplacement, position & pos, position & pos2, const position & posDrapeau, ushort & nbCoup, ushort & nbCoup2, const parametres & params);
char getch();
void initParams(parametres & params, const string & nomFichierConfig);
bool aGagne(position & pos, const position & posDrapeau);
#endif // JEU_H
