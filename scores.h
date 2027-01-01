#ifndef SCORES_H
#define SCORES_H

#include <vector>
#include "type.h"

vector<score> chargerScores(const string & nomFichier);
void ajouterScore (vector<score> & listeScores, const score & nouveauScore);
bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores);

#endif // SCORES_H
