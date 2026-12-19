#ifndef JEU_H
#define JEU_H

#include <string>
#include <map>
#include "type.h"
using namespace std;

map<string, char> chargerConfigYAML(const string & nomFichier,const map<string, char> & configDefaut);
void updateMat(matrice2D & mat, position & positionJoueur,const position & posDrapeau, int ordonnee, int abscisse,players & joueurs, const parametres & params);
void bougeJeton (matrice2D & mat, char deplacement, char & choix, position & pos, const position & posDrapeau, players & joueurs, const parametres & params);
void bougeJetonMulti (matrice2D & mat, char deplacement, char & choix, position & pos, position & pos2, const position & posDrapeau, players & joueurs, const parametres & params);
char getch();
void initParams(parametres & params, const string & nomFichierConfig);
void resetPlayers(players & joueurs);
#endif // JEU_H
