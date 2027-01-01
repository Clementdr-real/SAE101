#include <vector>
#include <stack>
#include <random>
#include <algorithm>
#include <fstream>

#include "labyrinthe.h"
#include "constantes.h"

using namespace std;

bool initJeuFichier(const std::string & nomFichier, matrice2D & labyrinthe, position & positionJoueur, position & positionDrapeau, parametres & params)
{
    ifstream f(nomFichier);
    if (!f.is_open()) return false;

    string ligneLue;
    getline(f, ligneLue);
    size_t pos = ligneLue.find(':');
    unsigned nbLignes = static_cast<unsigned>(stoi(ligneLue.substr(pos + 1)));
    getline(f, ligneLue);
    pos = ligneLue.find(':');
    unsigned nbColonnes = static_cast<unsigned>(stoi(ligneLue.substr(pos + 1)));
    getline(f, ligneLue);   // saute la ligne "joueur:"

    getline(f, ligneLue);   // lit "  ordonnee: 1"
    pos = ligneLue.find(':');
    positionJoueur.abscisse = static_cast<unsigned>(stoi(ligneLue.substr(pos + 1)));

    getline(f, ligneLue);   // lit "  abcisse: 1"
    pos = ligneLue.find(':');
    positionJoueur.ordonnee = static_cast<unsigned>(stoi(ligneLue.substr(pos + 1)));

    getline(f, ligneLue);   // saute la ligne "drapeau:"

    getline(f, ligneLue);   // lit "  ordonnee: 5" (la LIGNE)
    pos = ligneLue.find(':');
    positionDrapeau.abscisse = static_cast<unsigned>(stoi(ligneLue.substr(pos + 1)));

    getline(f, ligneLue);   // lit "  abscisse: 9" (la COLONNE)
    pos = ligneLue.find(':');
    positionDrapeau.ordonnee = static_cast<unsigned>(stoi(ligneLue.substr(pos + 1)));

    labyrinthe.clear();
    getline(f, ligneLue);

    for (unsigned i = 0; i < nbLignes; ++i)
    {
        if (!getline(f, ligneLue) || ligneLue.size() < 2)
            return false;

        string texte = ligneLue.substr(2);

        if (texte.size() != nbColonnes)
            return false;

        labyrinthe.push_back(ligne(texte.begin(), texte.end()));
    }

    labyrinthe[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleJoueur;
    labyrinthe[positionDrapeau.abscisse][positionDrapeau.ordonnee] = params.symboleDrapeau;

    return true;
}

bool estValide(int lignePos, int colPos, unsigned nbLignes, unsigned nbColonnes) {
    return (lignePos > 0 && lignePos < static_cast<int>(nbLignes) - 1 && colPos > 0 && colPos < static_cast<int>(nbColonnes) - 1);
}

// fonction basée sur la fonction de M. Casali et éditée en fonction de nos besoins
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & posDrapeau,const parametres & params) {
    labyrinthe.assign(nbLignes, ligne(nbColonnes, params.symboleMur));
    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    const int deltaLigne[4] = {-2, 2, 0, 0};
    const int deltaCol[4]   = {0, 0, -2, 2};

    // Départ en ligne 1, colonne 1
    position depart = {1, 1};
    labyrinthe[depart.abscisse][depart.ordonnee] = params.symboleVide;

    std::stack<position> pile;
    pile.push(depart);

    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleLigne = static_cast<int>(actuelle.abscisse) + deltaLigne[dir];
            int nouvelleCol   = static_cast<int>(actuelle.ordonnee) + deltaCol[dir];

            if (estValide(nouvelleLigne, nouvelleCol, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleLigne][nouvelleCol] == params.symboleMur){

                unsigned murLigne = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaLigne[dir] / 2);
                unsigned murCol   = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaCol[dir] / 2);
                labyrinthe[murLigne][murCol] = params.symboleVide;

                position suivante = {
                    static_cast<unsigned>(nouvelleLigne),
                    static_cast<unsigned>(nouvelleCol)
                };
                if (rand()%100+1>15) //toutes les 2 cases vides, a 15% de chance de faire apparaitre un garde et 5% de chance de faire apparaitre le bonus
                    labyrinthe[suivante.abscisse][suivante.ordonnee] = params.symboleVide;
                else if(rand()%100+1>95){
                    labyrinthe[suivante.abscisse][suivante.ordonnee] = params.symboleBonus;
                }
                else
                    labyrinthe[suivante.abscisse][suivante.ordonnee] = params.symboleGarde;
                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        if (!aAvance) {
            pile.pop();
        }
    }

    // Placement et sauvegarde de la position du joueur
    positionJoueur.abscisse = 0;
    positionJoueur.ordonnee = 1;
    labyrinthe[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleJoueur;

    // Placement et sauvegarde de la position de sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == params.symboleVide) {
            posDrapeau.abscisse = nbLignes - 1;
            posDrapeau.ordonnee = static_cast<unsigned>(col);
            labyrinthe[posDrapeau.abscisse][posDrapeau.ordonnee] = params.symboleDrapeau;
            break;
        }
    }
}

//modification de la fonction de M. Casali pour l'adapter a un mode multijoueur
void genererLabyrintheMulti(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & positionJoueur2, position & posDrapeau,const parametres & params) {
    labyrinthe.assign(nbLignes, ligne(nbColonnes, params.symboleMur));
    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    const int deltaLigne[4] = {-2, 2, 0, 0};
    const int deltaCol[4]   = {0, 0, -2, 2};

    // Départ en ligne 1, colonne 1
    position depart = {1, 1};
    labyrinthe[depart.abscisse][depart.ordonnee] = params.symboleVide;

    std::stack<position> pile;
    pile.push(depart);

    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleLigne = static_cast<int>(actuelle.abscisse) + deltaLigne[dir];
            int nouvelleCol   = static_cast<int>(actuelle.ordonnee) + deltaCol[dir];

            if (estValide(nouvelleLigne, nouvelleCol, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleLigne][nouvelleCol] == params.symboleMur){

                unsigned murLigne = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaLigne[dir] / 2);
                unsigned murCol   = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaCol[dir] / 2);
                labyrinthe[murLigne][murCol] = params.symboleVide;

                position suivante = {
                    static_cast<unsigned>(nouvelleLigne),
                    static_cast<unsigned>(nouvelleCol)
                };
                if (rand()%100+1>15) //toutes les 2 cases vides, a 15% de chance de faire apparaitre un garde et 5% de chance de faire apparaitre le bonus
                    labyrinthe[suivante.abscisse][suivante.ordonnee] = params.symboleVide;
                else if(rand()%100+1>95)
                    labyrinthe[suivante.abscisse][suivante.ordonnee] = params.symboleBonus;
                else
                    labyrinthe[suivante.abscisse][suivante.ordonnee] = params.symboleGarde;
                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        if (!aAvance) {
            pile.pop();
        }
    }

    // Placement et sauvegarde de la position du joueur
    positionJoueur.abscisse = 0;
    positionJoueur.ordonnee = 1;
    labyrinthe[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleJoueur;

    positionJoueur2.abscisse = 1;
    positionJoueur2.ordonnee = 0;
    labyrinthe[positionJoueur2.abscisse][positionJoueur2.ordonnee] = params.symboleJoueur2;

    // Placement et sauvegarde de la position de sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == params.symboleVide) {
            posDrapeau.abscisse = nbLignes - 1;
            posDrapeau.ordonnee = static_cast<unsigned>(col);
            labyrinthe[posDrapeau.abscisse][posDrapeau.ordonnee] = params.symboleDrapeau;
            break;
        }
    }
}