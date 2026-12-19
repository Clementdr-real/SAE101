#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <iostream>

#include "type.h"

void clearScreen();
void couleur(const unsigned & coul);
void afficheMatrice2D (const matrice2D & mat,players & joueurs, const parametres & params, char & choix);
void afficherTop10 (const vector<score> & listeScores);
void guiLeaderboardMenu();
void guiRulesMenu();
void guiLevelMenu();
void guiMainMenu();
void guiLeaderboardSelectionMenu();
void guiIntro();
#endif // AFFICHAGE_H