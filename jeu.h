// Commentaires rédigés avec l'aide d'une IA (Claude).
/** @file jeu.h */
#ifndef JEU_H
#define JEU_H

#include <string>
#include <map>
#include "type.h"
using namespace std;

/**
 * @brief Lit le fichier de configuration.
 * @param nomFichier Le fichier à lire.
 * @param configDefaut Les valeurs utilisées par défaut.
 * @return Les réglages, par nom.
 */
map<string, char> chargerConfigYAML(const string & nomFichier,const map<string, char> & configDefaut);
/**
 * @brief Déplace un joueur d'une case, si c'est possible.
 * @param mat La grille.
 * @param positionJoueur Position du joueur.
 * @param posDrapeau Position de l'arrivée.
 * @param ordonnee Décalage en colonne.
 * @param abscisse Décalage en ligne.
 * @param malus Malus du joueur.
 * @param lives Vies du joueur.
 * @param params Les réglages du jeu.
 */
void updateMat(matrice2D & mat, position & positionJoueur,const position & posDrapeau, int ordonnee, int abscisse, ushort & malus, ushort & lives, const parametres & params);
/**
 * @brief Déplace chaque garde au hasard vers une case voisine vide.
 * @param grille La grille du labyrinthe.
 * @param params Les réglages du jeu.
 */
void deplacerGardes(matrice2D & grille, const parametres & params);
/**
 * @brief Fait tourner une partie à un joueur jusqu'à l'arrivée.
 * @param mat La grille.
 * @param deplacement Dernière touche tapée.
 * @param choix Le mode choisi.
 * @param pos Position du joueur.
 * @param posDrapeau Position de l'arrivée.
 * @param joueurs Les coups, malus et vies des joueurs.
 * @param params Les réglages du jeu.
 */
void bougeJeton (matrice2D & mat, char deplacement, char & choix, position & pos, const position & posDrapeau, players & joueurs, const parametres & params);
/**
 * @brief Fait tourner une partie à deux jusqu'à ce que les deux arrivent.
 * @param mat La grille.
 * @param deplacement Dernière touche tapée.
 * @param choix Le mode choisi.
 * @param pos Position du joueur 1.
 * @param pos2 Position du joueur 2.
 * @param posDrapeau Position de l'arrivée.
 * @param joueurs Les coups, malus et vies des joueurs.
 * @param params Les réglages du jeu.
 */
void bougeJetonMulti (matrice2D & mat, char deplacement, char & choix, position & pos, position & pos2, const position & posDrapeau, players & joueurs, const parametres & params);
/**
 * @brief Lit une touche sans attendre la touche Entrée.
 * @return La touche tapée.
 */
char getch();
/**
 * @brief Compte un tour et change jour/nuit quand il le faut.
 * @param cycle Le cycle en cours.
 */
void avancerCycle(cycleJourNuit & cycle);
/**
 * @brief Remplit les réglages à partir du fichier de configuration.
 * @param params Les réglages du jeu.
 * @param nomFichierConfig Le fichier à lire.
 */
void initParams(parametres & params, const string & nomFichierConfig);
/**
 * @brief Remet les compteurs à zéro avant une partie.
 * @param joueurs Les coups, malus et vies des joueurs.
 */
void resetPlayers(players & joueurs);
/**
 * @brief Renvoie au départ un joueur qui n'a plus de vies, avec un malus.
 * @param mat La grille.
 * @param pos Position du joueur.
 * @param depart Position de départ.
 * @param vies Vies du joueur.
 * @param malus Malus du joueur.
 * @param symbole Symbole du joueur.
 * @param params Les réglages du jeu.
 */
void respawnSiMort(matrice2D & mat, position & pos, const position & depart, ushort & vies, ushort & malus, char symbole, const parametres & params);


#endif // JEU_H
