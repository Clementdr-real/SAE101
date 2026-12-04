#include <iostream>
#include <termios.h>
#include <unistd.h>
#include "type.h"
#include "constantes.h"
using namespace std;

void clearScreen () {
    cout << "\033[H\033[2J";
}

void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}


void afficheMatrice2D (const matrice2D & mat)
{
    for(unsigned i=0;i<mat[0].size()+2;++i) cout<<'-';
    cout<< endl;

    for(unsigned i=0; i<mat.size();++i)
    {
        cout<<"|";
        for(unsigned j=0;j<mat[i].size();++j)
        {
            if(mat[i][j] == 'X')
            {
                couleur(kRouge);
                cout<<mat[i][j];
                couleur(kReset);
            }
            else if(mat[i][j]=='O')
            {
                couleur(kBleu);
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

void afficheResult(const matrice2D & mat,ushort & nbCoup){
    clearScreen();
    afficheMatrice2D(mat);
    cout << "Bravo, vous avez gagné en : " << nbCoup << "coups !" << endl;
}

char getch() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}