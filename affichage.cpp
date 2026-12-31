#include <iostream>
#include <cctype>

#include "jeu.h"
#include "affichage.h"
#include "constantes.h"

using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}
void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}

bool estVisible(int i, int j, const position & pos, int rayon)
{
    int ligneJoueur   = pos.abscisse;
    int colonneJoueur = pos.ordonnee;

    bool bonneLigne   = i >= ligneJoueur - rayon   && i <= ligneJoueur + rayon;
    bool bonneColonne = j >= colonneJoueur - rayon && j <= colonneJoueur + rayon;

    return bonneLigne && bonneColonne;
}

void afficheMatrice2D (const matrice2D & mat, players & joueurs, const parametres & params, char & choix, const cycleJourNuit & cycle, const position & pos1, const position & pos2){
    int rayon;

    if (cycle.estJour)
        rayon = kRayonJour;
    else
        rayon = kRayonNuit;

    for(unsigned i=0;i<mat[0].size()+2;++i) cout<<'-';
    cout<< endl;

    for(unsigned i=0; i<mat.size();++i)
    {
        cout<<"|";
        for(unsigned j=0;j<mat[i].size();++j)
        {
            
            if (!estVisible(i, j, pos1, rayon) && !estVisible(i, j, pos2, rayon))
            {
                cout << kBrouillard;
            }
            else if (mat[i][j] == params.symboleJoueur || mat[i][j] == params.symboleJoueur2)
            {
                couleur(params.couleurJoueur);
                cout<<mat[i][j];
                couleur(kReset);
            }
            else if(mat[i][j]==params.symboleDrapeau)
            {
                couleur(params.couleurDrapeau);
                cout<<mat[i][j];
                couleur(kReset);
            }
            else if(mat[i][j]==params.symboleMur)
            {
                couleur(params.couleurMur);
                cout<<mat[i][j];
                couleur(kReset);
            }
            else if(mat[i][j]==params.symboleHeal)
            {
                couleur(params.couleurHeal);
                cout<<mat[i][j];
                couleur(kReset);
            }
            else if(mat[i][j]==params.symboleGarde)
            {
                couleur(params.couleurGarde);
                cout<<mat[i][j];
                couleur(kReset);
            }
            else
                cout<<mat[i][j];
        }
        cout<<'|'<<endl;
    }

    for(unsigned k=0 ; k<mat[0].size()+2;++k) cout<<"-";
    cout<<endl;

    if (choix=='4'){ //choix =4 designe le choix du menu principal et 4 est le mode multijoueur
        cout << "J1 : " << "    coups : " << joueurs.J1coups << "   malus : " << joueurs.J1malus << "   vies : ";
        couleur(params.couleurHeart);
        for(size_t i=0;i<joueurs.J1lives;++i) cout << "♥"; //des boucles for qui affichent les symboles coeurs en focntion de la vie du joueur
        cout <<endl;
        couleur(kReset);
        cout << "J2 : " << "    coups : " << joueurs.J2coups << "   malus : " << joueurs.J2malus << "  vies : ";
        couleur(params.couleurHeart);
        for(size_t i=0;i<joueurs.J2lives;++i) cout << "♥";
        cout <<endl;
        couleur(kReset);
    }
    else {  //si on est pas dans le mode multijoueur on n'affiche que les stats d'une seule personne
        cout << "coups : " << joueurs.J1coups << "  malus : " << joueurs.J1malus << "   vies : ";
        couleur(params.couleurHeart);
        for(size_t i=0;i<joueurs.J1lives;++i) cout << "♥";
        cout << endl;
        couleur(kReset);
    }
}

void afficherTop10 (const vector<score> & listeScores){
    clearScreen();
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|          "  << "  C L A S S E M E N T " << listeScores[0].niveau <<  "       |"<< endl;
    for(size_t n=0;n<listeScores.size();++n){
        cout << n+1 << "     " << listeScores[n].pseudo << "       " << listeScores[n].nbCoups << endl;
    }
}

void guiMainMenu(){
    clearScreen();
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|          M E N U   P R I N C I P A L         |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|      [1]  REGLES DU JEU                      |" << endl;
    cout << "|      [2]  NIVEAUX PRINCIPAUX                 |" << endl;
    cout << "|      [3]  NIVEAU ALEATOIRE                   |" << endl;
    cout << "|      [4]  MODE MULTIJOUEUR                   |" << endl;
    cout << "|      [5]  MEILLEURS SCORES                   |" << endl;
    cout << "|      [0]  QUITTER                            |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "  Tapez votre choix (0-5) : " << endl;
}

void guiLevelMenu(){
    clearScreen();
    cout << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|     N I V E A U X   P R I N C I P A U X      |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|      [1]  NIVEAU 1                           |" << endl;
    cout << "|      [2]  NIVEAU 2                           |" << endl;
    cout << "|      [3]  NIVEAU 3                           |" << endl;
    cout << "|      [4]  NIVEAU 4                           |" << endl;
    cout << "|      [5]  NIVEAU 5                           |" << endl;
    cout << "|      [0]  RETOUR                             |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "  Tapez votre choix (0-5) : " << endl;
}

void guiRulesMenu(){
    clearScreen();
    cout << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|     R E G L E S      D U      J E U          |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "| -Vous commencez la partie avec 3 vies, si    |" << endl;
    cout << "|  vous perdez ces 3 vies vous réapparaitrez   |" << endl;
    cout << "|  au debut du labyrinthe avec vos 3 vies      |" << endl;
    cout << "| -Vous pouvez vous soigner une vie avec le    |" << endl;
    cout << "|  symbole +                                   |" << endl;
    cout << "| -Les gardes (M) ont 70% de chances de mourir |" << endl;
    cout << "|  quand un joueur les attaque, sinon le joueur|" << endl;
    cout << "|  perd 1 vie                                  |" << endl;
    cout << "| -Malus : 10 de malus quand on perd une vie   |" << endl;
    cout << "|          30 de malus quand on perd notre     |" << endl;
    cout << "|          derniere vie                        |" << endl;
    cout << "| -Jour nuit :                                            |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
}

void guiLeaderboardMenu(){
    clearScreen();
    cout << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|              C L A S S E M E N T             |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "|  TOP:          PSEUDO:          SCORE:       |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
}

void guiLeaderboardSelectionMenu(){
    clearScreen();
    cout << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|   C L A S S E M E N T  D E S  N I V E A U X  |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "|                                              |" << endl;
    cout << "|      [1]  CLASSEMENT NIVEAU 1                |" << endl;
    cout << "|      [2]  CLASSEMENT NIVEAU 2                |" << endl;
    cout << "|      [3]  CLASSEMENT NIVEAU 3                |" << endl;
    cout << "|      [4]  CLASSEMENT NIVEAU 4                |" << endl;
    cout << "|      [5]  CLASSEMENT NIVEAU 5                |" << endl;
    cout << "|      [0]  RETOUR                             |" << endl;
    cout << "|                                              |" << endl;
    cout << "================================================" << endl;
    cout << "  Tapez votre choix (0-5) : " << endl;
}

void guiIntro(){
    char touche;

    clearScreen();
    cout << "╔╦╗╦ ╦╔═╗  ╔═╗╔═╗╦  ╔═╗╔═╗╔╦╗╦╔═╗╦    ╔═╗╔═╗╦═╗╔═╗" << endl;
    cout << " ║ ╠═╣║╣   ║  ║╣ ║  ║╣ ╚═╗ ║ ║╠═╣║    ║  ║ ║╠╦╝║╣ " << endl;
    cout << " ╩ ╩ ╩╚═╝  ╚═╝╚═╝╩═╝╚═╝╚═╝ ╩ ╩╩ ╩╩═╝  ╚═╝╚═╝╩╚═╚═╝" << endl;
    cout << endl << endl << "Appuyez sur Q pour passer à la suite ou sur D pour skip le prologue" << endl << endl;
    do {                                   // on redemande tant que ce n'est pas Q
        touche = toupper(getch());
        if (touche != 'Q' && touche != 'D')
            cout << "Mauvaise touche, réessaie" << endl;
    } while (touche != 'Q' && touche !='D');
    // ----- LORE -----
    if (touche=='Q'){
        clearScreen();
        cout << "╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║               ◆  2189 : LA CHUTE DU NOYAU  ◆               ║" << endl;
        cout << "╠═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆╣" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ En 2189, plusieurs mystérieux objets venus du ciel         ║" << endl;
        cout << "║ s'écrasent sur Terre. parmi ces artefacts un se fait       ║" << endl;
        cout << "║ plus remarquer que les autres, le Noyau Céleste. Il possède║" << endl;
        cout << "║ des pouvoirs extraordinaires capables de modifier les lois ║" << endl;
        cout << "║de la réalité.                                              ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;
        cout << endl << "Appuyez sur une touche pour continuer..." << endl;
        getch();

        clearScreen();
        cout << "╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                      ◆  LES PROFOS  ◆                      ║" << endl;
        cout << "╠═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆╣" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ Rapidement, plusieurs individus prennent le contrôle des   ║" << endl;
        cout << "║ objets et décident d'utiliser leurs pouvoir pour dominer   ║" << endl;
        cout << "║ le monde. Ils forment une faction appelée les Profos.      ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;
        cout << endl << "Appuyez sur une touche pour continuer..." << endl;
        getch();

        clearScreen();
        cout << "╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                    ◆  LES VEILLEURS  ◆                     ║" << endl;
        cout << "╠═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆╣" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ Face à cette menace, un groupe de résistants nommé         ║" << endl;
        cout << "║ les Veilleurs se forme avec un objectif : détruire         ║" << endl;
        cout << "║ tout les artefacts et libérer l'humanité de leur influence.║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;
        cout << endl << "Appuyez sur une touche pour continuer..." << endl;
        getch();

        clearScreen();
        cout << "╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║                    ◆  LE SANCTUAIRE  ◆                     ║" << endl;
        cout << "╠═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆╣" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ Cependant, les Profos construisent d'immenses labyrinthes  ║" << endl;
        cout << "║ appelés les Sanctuaires, dans lesquels ils cachent les     ║" << endl;
        cout << "║ Noyaux Célestes afin de les protéger des Veilleurs.        ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;
        cout << endl << "Appuyez sur une touche pour continuer..." << endl;
        getch();

        clearScreen();
        cout << "╔════════════════════════════════════════════════════════════╗" << endl;
        cout << "║              ◆  2218 : LA GUERRE CONTINUE  ◆               ║" << endl;
        cout << "╠═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆═◆╣" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ Le monde est toujours divisé en deux factions.             ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ LES PROFOS : protéger les Noyaux Célestes et empêcher      ║" << endl;
        cout << "║ quiconque de les récupérer.                                ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ LES VEILLEURS : infiltrer les Sanctuaires, récupérer       ║" << endl;
        cout << "║ les artefacts et les détruire pour sauver le monde.        ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "║ La guerre continue à travers des affrontements dans les    ║" << endl;
        cout << "║ labyrinthe.                                                ║" << endl;
        cout << "║                                                            ║" << endl;
        cout << "╚════════════════════════════════════════════════════════════╝" << endl;
        cout << endl << "Appuyez sur une touche pour accéder au menu..." << endl;
        getch();
    }
}

