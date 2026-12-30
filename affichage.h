#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <iostream>

#include "type.h"

void clearScreen();
void couleur(const unsigned & coul);
void afficheMatrice2D (const matrice2D & mat, players & joueurs, const parametres & params, char & choix, const cycleJourNuit & cycle, const position & pos1, const position & pos2)
void afficherTop10 (const vector<score> & listeScores);
void guiLeaderboardMenu();
void guiRulesMenu();
void guiLevelMenu();
void guiMainMenu();
void guiLeaderboardSelectionMenu();
void guiIntro();

bool estVisible(unsigned i, unsigned j, const position & pos, unsigned rayon)
#endif // AFFICHAGE_H