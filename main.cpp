/**
 * @file main.cpp
 * @brief Le point de départ du jeu : on choisit un mode, puis on joue.
 */

#include <iostream>
#include "type.h"
#include "labyrinthe.h"
#include "constantes.h"

char getch();
using namespace std;

// Ces fonctions sont codées dans d'autres fichiers (jeu.cpp, labyrinthe.cpp
// et affichage.cpp). On les déclare ici pour que main puisse les utiliser.
void bougeJeton (matrice2D & mat, char deplacement, position & pos, ushort & nbCoup);
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes, position & positionJoueur, position & posDrapeau);
bool aGagne(position & pos, const position & posDrapeau);
void afficheResult(const matrice2D & mat, ushort & nbCoup);

/**
 * @brief Lance une partie du début à la fin.
 * @return 0 si tout s'est bien passé, 1 s'il y a eu un problème
 */
int main()
{
    // On prépare ce dont on a besoin pour jouer : la grille, l'endroit où
    // se trouvent le joueur et le drapeau, la touche tapée et le compteur de coups.
    matrice2D grille;
    position positionJoueur;
    position posDrapeau;
    char deplacement = ' ';
    ushort coups = 0;

    // Au lancement, on demande au joueur comment il veut jouer : sur un
    // labyrinthe créé au hasard (1) ou sur un niveau écrit dans un fichier (2).
    // Si la touche n'est ni 1 ni 2, on arrête tout de suite.
    cout << "1 : labyrinthe aleatoire" << endl;
    cout << "2 : niveau depuis un fichier" << endl;
    char choix = getch();
    guiMainMenu(); // afficher l'interface du menu principal
while(choix!=5){ //tant que le joueur ne choisi pas de quitter le jeu, le programme ne se termine pas
    switch choix { //selon le choix du joueur il peut acceder a differentes choses dans le jeu
        case 1: //lire les regles
            cout << endl << "--- Regles du jeu ---" << endl << endl;
            //afficher les regles du jeu quand elles seront faites
            break;
        case 2: //niveaux prédéfinis
            cout << endl << "--- Niveaux principaux ---" << endl << endl;
            guiLevelMenu(); //afficher l'interface du menu des niveaux predefinis
            choix = getch(); //le joueur peut maintenant choisir entre les differents niveaux
            switch choix {
                case 1: // le joueur a choisi le niveau 1
                    cout << endl << "--- Niveau 1 ---" << endl;
                    // Si le fichier est introuvable ou mal écrit, la fonction renvoie false.
                    // On préfère s'arrêter ici plutôt que de jouer sur une grille vide.
                    if (!initJeuFichier("niveau1.yaml", grille, positionJoueur, posDrapeau)){
                        cout << "Erreur : impossible de charger le niveau." << endl;
                        return 1;
                    }
                    else { //sinon lancer le jeu sur le niveau 1
                        initJeuFichier("niveau1.yaml", grille, positionJoueur, posDrapeau)
                    }
                    break;
                case 0: //retour au menu principal
                    break;
                default:
                    cout << endl << "Choix invalide, recommencez." << endl;
            }
            break;
        case 3: //le joueur a choisi de lan,cer un niveau aleatoire
            cout << endl << "--- Niveau aleatoire ---" << endl << endl;
            genererLabyrinthe(grille, 15, 50, positionJoueur, posDrapeau);
            // La partie : à chaque tour, on affiche la grille, on lit une touche
            // et on déplace le joueur si c'est possible (pas de mur devant lui).
            // On recommence jusqu'à ce qu'il arrive sur le drapeau.
            while (aGagne(positionJoueur, posDrapeau) == false)
            {
                bougeJeton(grille, deplacement, positionJoueur, coups);
            }

            // Gagné ! On montre la grille finale avec le nombre de coups.
            afficheResult(grille, coups);
            break;
        case 4:
            cout << endl << "--- Meilleurs scores ---" << endl << endl;
            //tableau des meilleurs scores a implementer
            break;
        case 5: //sortie de la boucle while donc du programme
            cout << endl << "A bientot !" << endl;
            break;
        default:
            cout << endl << "Choix invalide, recommencez." << endl << endl;
    }
}
    return 0;
}
