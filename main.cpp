#include "type.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "affichage.h"
#include "constantes.h"
#include "scores.h"

using namespace std;


int main()
{
    matrice2D grille;
    position positionJoueur;
    position posDrapeau;
    char deplacement=' ';
    ushort tours = 0;
    parametres params;
    string pseudo;
    string level;
    vector<score> classement;//=chargerScores("scores.yaml");
    initParams(params, "config.yaml");
    char choix=' ';

    while(choix!='0') {
        guiMainMenu(); // afficher l'interface du menu principal
        choix = getch();
        switch (choix) {
            case '1':
                guiRulesMenu();
                cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                getch();   // attend une touche avant de continuer
                break;
            case '2':{
                guiLevelMenu(); //afficher l'interface du menu des niveaux predefinis
                char choixLvl=getch();
                string nomFichierLvl = string("levels/level") + choixLvl + ".yaml";
                string nomFichierLb = string("leaderboards/scores") + choixLvl + ".yaml";
                if (choixLvl=='0'){
                    break;
                }
                else if (!initJeuFichier(nomFichierLvl,grille,positionJoueur,posDrapeau,params)){
                    cout << "erreur" << endl;
                    cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                    getch();   // attend une touche avant de continuer
                }
                else {
                    classement = chargerScores(nomFichierLb);
                    bougeJeton(grille, deplacement, positionJoueur, posDrapeau, tours, params);
                    cout << endl << "bravo veuillez enregistrer votre pseudo dans le classement : " << endl;
                    cin >> pseudo;
                    level=string("niveau ")+choixLvl;
                    score nvScore={pseudo,tours,level};
                    ajouterScore (classement, nvScore);
                    sauvegarderScores (nomFichierLb, classement);
                    clearScreen();
                    afficherTop10(classement);
                    tours=0;
                    cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                    getch();
                }
                break;
            }
            case '3':{
                ushort choixColonne;
                ushort choixLigne;
                cout << "Choisissez un nombre de colonnes supérieur a 5 : " << endl;
                cin >> choixColonne;
                if(choixColonne<5)
                    choixColonne=5;

                if(choixColonne%2==0)
                    choixColonne+=1;

                cout << endl << "Choisissez un nombre de lignes supérieur a 5 : " << endl;
                cin >> choixLigne;

                if(choixLigne<5)
                    choixLigne=5;

                if(choixLigne%2==0)
                    choixLigne+=1;

                //if (choixColonne<5 || choixLignes )
                genererLabyrinthe(grille, choixColonne, choixLigne, positionJoueur, posDrapeau, params);
                bougeJeton(grille, deplacement, positionJoueur, posDrapeau, tours, params);
                cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                tours=0;
                getch();
                break;
            }
            case '4':
                break;
            case '5':{
                guiLeaderboardSelectionMenu(); //afficher l'interface du menu des niveaux predefinis
                char choixLb=getch();
                string nomFichierLb = string("leaderboards/scores") + choixLb + ".yaml";
                classement = chargerScores(nomFichierLb);
                if (choixLb!='0' && classement.size()>=1){
                    afficherTop10(classement);
                    cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                    getch();
                }
                else if (choixLb==0){
                    break;
                }
                else {
                    cout << endl << "Choix invalide ou il n'y a pas encore de scores ici, appuyez sur une touche pour revenir au menu..." << endl;
                    getch();
                }
                break;
            }
            case '0':
                break;
            default:
                cout << endl << "Choix invalide, recommencez." << endl << endl;
            }
        }
    return 0;
    }

  /*  //chargerScores("scores.yaml");
    cout << "1 pour vrai niveau et 2 pour random";
    cin >> choix;
    if (choix==1){
        if(!initJeuFichier("levels/level1.yaml",grille,positionJoueur,posDrapeau,params))
            cout << "erreur" << endl;
        else {
            bougeJeton(grille, deplacement, positionJoueur, posDrapeau, tours, params);
            cout << "bravo veuillez enregistrer votre pseudo dans le classement : " << endl;
            cin >> pseudo;
            level="niveau 1";
            score nvScore={pseudo,tours,level};
            ajouterScore (classement, nvScore);
            sauvegarderScores ("scores.yaml", classement);
            afficherTop10(classement);
        }
    }
    else {
        genererLabyrinthe(grille, 15, 50, positionJoueur, posDrapeau, params);
        bougeJeton(grille, deplacement, positionJoueur, posDrapeau, tours, params);
    }
}
*/