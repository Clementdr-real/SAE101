#include <iostream>
#include <cctype>
#include "affichage.h"
#include "constantes.h"

using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}
void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}
void afficheMatrice2D (const matrice2D & mat, const parametres & params){
    for(unsigned i=0;i<mat[0].size()+2;++i) cout<<'-';
    cout<< endl;

    for(unsigned i=0; i<mat.size();++i)
    {
        cout<<"|";
        for(unsigned j=0;j<mat[i].size();++j)
        {
            if(mat[i][j] == params.symboleJoueur)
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
            else
                cout<<mat[i][j];
        }
        cout<<'|'<<endl;
    }

    for(unsigned k=0 ; k<mat[0].size()+2;++k) cout<<"-";
    cout<<endl;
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
    cout << "|  blablablabla                                |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
    cout << "|                                              |" << endl;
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