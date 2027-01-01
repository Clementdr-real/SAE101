/** @file affichage.h */
#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <iostream>

#include "type.h"

/**
 * @brief Efface le terminal.
 */
void clearScreen();
/**
 * @brief Change la couleur du texte.
 * @param coul Le code de la couleur.
 */
void couleur(const unsigned & coul);
/**
 * @brief Affiche la grille avec le brouillard, puis les coups et les vies.
 * @param mat La grille.
 * @param joueurs Les coups, malus et vies des joueurs.
 * @param params Les réglages du jeu.
 * @param choix Le mode choisi dans le menu.
 * @param cycle Jour ou nuit.
 * @param pos1 Position du joueur 1.
 * @param pos2 Position du joueur 2.
 */
void afficheMatrice2D (const matrice2D & mat, players & joueurs, const parametres & params, char & choix, const cycleJourNuit & cycle, const position & pos1, const position & pos2);
/**
 * @brief Affiche le classement d'un niveau.
 * @param listeScores Les scores, du meilleur au moins bon.
 */
void afficherTop10 (const vector<score> & listeScores);
/**
 * @brief Affiche les règles du jeu.
 */
void guiRulesMenu();
/**
 * @brief Affiche le menu de choix du niveau.
 */
void guiLevelMenu();
/**
 * @brief Affiche le menu principal.
 */
void guiMainMenu();
/**
 * @brief Affiche le menu de choix du classement.
 */
void guiLeaderboardSelectionMenu();
/**
 * @brief Affiche l'écran titre et, si on le souhaite, l'histoire.
 */
void guiIntro();

/**
 * @brief Indique si une case est assez proche d'un joueur pour être vue.
 * @param i Ligne de la case.
 * @param j Colonne de la case.
 * @param pos Position du joueur.
 * @param rayon Distance de vue.
 * @return true si la case est visible.
 */
bool estVisible(int i, int j, const position & pos, int rayon);
#endif // endif pour -> AFFICHAGE_H
