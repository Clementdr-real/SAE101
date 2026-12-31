#ifndef JEU_H
#define JEU_H

#include <string>
#include <map>
#include "type.h"
using namespace std;

map<string, char> chargerConfigYAML(const string & nomFichier,const map<string, char> & configDefaut);
void updateMat(matrice2D & mat, position & positionJoueur,const position & posDrapeau, int ordonnee, int abscisse, ushort & malus, ushort & lives, players & joueurs, const parametres & params);
void deplacerGardes(matrice2D & grille, const parametres & params);
void bougeJeton (matrice2D & mat, char deplacement, char & choix, position & pos, const position & posDrapeau, players & joueurs, const parametres & params);
void bougeJetonMulti (matrice2D & mat, char deplacement, char & choix, position & pos, position & pos2, const position & posDrapeau, players & joueurs, const parametres & params);
char getch();
void avancerCycle(cycleJourNuit & cycle);
void initParams(parametres & params, const string & nomFichierConfig);
void resetPlayers(players & joueurs);
void respawnSiMort(matrice2D & mat, position & pos, const position & depart, ushort & vies, ushort & malus, char symbole, const parametres & params);


#endif // JEU_H