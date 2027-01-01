// Commentaires rédigés avec l'aide d'une IA (Claude).
/** @file scores.h */
#ifndef SCORES_H
#define SCORES_H

#include <vector>
#include "type.h"

/**
 * @brief Lit les scores d'un fichier.
 * @param nomFichier Le fichier des scores.
 * @return La liste des scores, vide si le fichier ne s'ouvre pas.
 */
vector<score> chargerScores(const string & nomFichier);
/**
 * @brief Ajoute un score, trie la liste et garde les 10 meilleurs.
 * @param listeScores La liste à modifier.
 * @param nouveauScore Le score à ajouter.
 */
void ajouterScore (vector<score> & listeScores, const score & nouveauScore);
/**
 * @brief Écrit les scores dans un fichier.
 * @param nomFichier Le fichier à écrire.
 * @param listeScores Les scores à enregistrer.
 * @return false si le fichier ne s'ouvre pas.
 */
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores);

#endif // SCORES_H
