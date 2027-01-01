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
    position positionJoueur2;
    position posDrapeau;
    char deplacement=' ';
    parametres params;
    players joueurs;
    string pseudo;
    string level;
    string trash;  //crée une variable "poubelle" pour pouvoir utiliser des cin pour empecher que le joueur skip le score sans faire expres comme avec getch
    vector<score> classement;
    initParams(params, "config.yaml");
    resetPlayers(joueurs);
    char choix=' ';

    guiIntro();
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
                while (true){
                guiLevelMenu(); //afficher l'interface du menu des niveaux predefinis
                char choixLvl=getch();
                if(choixLvl=='0')break;
                string nomFichierLvl = string("levels/level") + choixLvl + ".yaml";
                string nomFichierLb = string("leaderboards/scores") + choixLvl + ".yaml";
                if (!initJeuFichier(nomFichierLvl,grille,positionJoueur,posDrapeau,params)){
                    cout << "erreur, veuillez mettre le bon repertoire de travail dans projet>parametres d'execution>repertoir de travail" << endl;
                    cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                    getch();   // attend une touche avant de continuer
                }
                else {
                    classement = chargerScores(nomFichierLb);
                    bougeJeton(grille, deplacement,choix, positionJoueur, posDrapeau, joueurs, params);
                    cout << endl << "bravo veuillez enregistrer votre pseudo dans le classement : " << endl;
                    cin >> pseudo;
                    level=string("niveau ")+choixLvl; // on concatene le numero du niveau avec le texte "niveau " pour le stokcer dans les scores
                    score nvScore={pseudo,joueurs.J1score,level};
                    ajouterScore (classement, nvScore);
                    sauvegarderScores (nomFichierLb, classement);
                    clearScreen();
                    afficherTop10(classement);
                    resetPlayers(joueurs);
                    cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                    cin >> trash;
                }
                }
                break;
                }
            case '3':{
                ushort choixColonne;
                ushort choixLigne;
                string saisie;
                cout << "Choisissez un nombre de colonnes supérieur a 5 : " << endl;
                cin >> saisie;
                if(!isdigit(saisie[0]) || saisie.size()>2 || stoi(saisie)<5) // si le 1 charactere de la string est pas un chiffre ou si taille>2 (plus de 99) ou si le chiffre < 5
                    choixColonne=5;
                else
                    choixColonne=stoi(saisie);

                if(choixColonne%2==0)
                    choixColonne+=1;

                cout << endl << "Choisissez un nombre de lignes supérieur a 5 : " << endl;
                cin >> saisie;

                if(!isdigit(saisie[0]) || saisie.size()>2 || stoi(saisie)<5)
                    choixLigne=5;
                else
                    choixLigne=stoi(saisie);

                if(choixLigne%2==0)
                    choixLigne+=1;

                genererLabyrinthe(grille, choixLigne, choixColonne, positionJoueur, posDrapeau, params);
                bougeJeton(grille, deplacement,choix, positionJoueur, posDrapeau, joueurs, params);
                cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                resetPlayers(joueurs);
                cin >> trash;
                break;
            }
            case '4':{
                ushort choixColonne;
                ushort choixLigne;
                string saisie;
                cout << "Choisissez un nombre de colonnes entre 5 et 99 : " << endl;
                cin >> saisie;
                if(!isdigit(saisie[0]) || saisie.size()>2 || stoi(saisie)<5) // si le 1 charactere de la string est pas un chiffre ou si taille>2 (plus de 99) ou si le chiffre < 5
                    choixColonne=5;
                else
                    choixColonne=stoi(saisie);

                if(choixColonne%2==0)
                    choixColonne+=1;

                cout << endl << "Choisissez un nombre de lignes entre 5 et 99 : " << endl;
                cin >> saisie;

                if(!isdigit(saisie[0]) || saisie.size()>2 || stoi(saisie)<5)
                    choixLigne=5;
                else
                    choixLigne=stoi(saisie);

                if(choixLigne%2==0)
                    choixLigne+=1;

                //if (choixColonne<5 || choixLignes )
                genererLabyrintheMulti(grille, choixLigne, choixColonne, positionJoueur, positionJoueur2, posDrapeau, params);
                bougeJetonMulti(grille, deplacement,choix, positionJoueur, positionJoueur2, posDrapeau, joueurs, params);
                cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                resetPlayers(joueurs);
                cin >> trash;
                break;
            }
            case '5':{
                guiLeaderboardSelectionMenu(); //afficher l'interface du menu des niveaux predefinis
                char choixLb=getch();
                string nomFichierLb = string("leaderboards/scores") + choixLb + ".yaml"; // ajoute le numero choisi entre les textes "leaderboards/scores" et ".yaml" pour ouvrir directement le fichier souhaité
                classement = chargerScores(nomFichierLb);
                if (choixLb!='0' && classement.size()>=1){ //si on ne fait pas retour et que la taille du fichier chargé est superieure ou egale a 1 (pour ne pas afficher de classement vide)
                    afficherTop10(classement);
                    cout << endl << "Appuyez sur une touche pour revenir au menu..." << endl;
                    getch();
                }
                else if (choixLb=='0'){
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
