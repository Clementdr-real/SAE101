#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <random>
#include <algorithm>
#include <termios.h>
#include <unistd.h>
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

