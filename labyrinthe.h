// Commentaires rédigés avec l'aide d'une IA (Claude).
/** @file labyrinthe.h */
#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "type.h"

/**
 * @brief Vérifie qu'une case est dans la grille, hors bordure.
 * @param lignePos Ligne testée.
 * @param colPos Colonne testée.
 * @param nbLignes Nombre de lignes.
 * @param nbColonnes Nombre de colonnes.
 * @return true si la case est utilisable.
 */
bool estValide(int lignePos, int colPos, unsigned nbLignes, unsigned nbColonnes);
/**
 * @brief Crée un labyrinthe au hasard pour un joueur.
 * @param labyrinthe La grille à remplir.
 * @param nbLignes Nombre de lignes.
 * @param nbColonnes Nombre de colonnes.
 * @param positionJoueur Départ du joueur.
 * @param posDrapeau Position de l'arrivée.
 * @param params Les réglages du jeu.
 */
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & posDrapeau,const parametres & params);
/**
 * @brief Charge un niveau depuis un fichier.
 * @param nomFichier Le fichier du niveau.
 * @param labyrinthe La grille à remplir.
 * @param positionJoueur Départ du joueur.
 * @param positionDrapeau Position de l'arrivée.
 * @param params Les réglages du jeu.
 * @return false si le chargement échoue.
 */
bool initJeuFichier(const std::string & nomFichier, matrice2D & labyrinthe, position & positionJoueur, position & positionDrapeau, parametres & params);
/**
 * @brief Crée un labyrinthe au hasard pour deux joueurs.
 * @param labyrinthe La grille à remplir.
 * @param nbLignes Nombre de lignes.
 * @param nbColonnes Nombre de colonnes.
 * @param positionJoueur Départ du joueur 1.
 * @param positionJoueur2 Départ du joueur 2.
 * @param posDrapeau Position de l'arrivée.
 * @param params Les réglages du jeu.
 */
void genererLabyrintheMulti(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & positionJoueur2, position & posDrapeau,const parametres & params);
#endif // LABYRINTHE_H
