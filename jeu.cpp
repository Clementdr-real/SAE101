#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <termios.h>
#include <unistd.h>

#include "jeu.h"
#include "affichage.h"
#include "constantes.h"
#include "type.h"

using namespace std;


map<string, char> chargerConfigYAML(const string & nomFichier, const map<string, char> & configDefaut) {
    map<string, char> config = configDefaut;
    ifstream fichier(nomFichier);
    string cle;
    char valeur;
    if (!fichier) {
        return config;
    }
    else{
        string ligne;
        for (;!fichier.eof();)
        {
        getline(fichier,ligne);
        unsigned pos = ligne.find(':');
        if(pos>1000)
        {
            return config;
        }
        else{
            cle = ligne.substr(0, pos);
            valeur = ligne[pos + 2];
        }
            config[cle] = valeur;
        }
        }
    return config;
    }

void updateMat(matrice2D & mat, position & positionJoueur, int ordonnee, int abscisse, const parametres & params)
{
    if ((abscisse < 0 && positionJoueur.abscisse == 0) ||
        (abscisse > 0 && positionJoueur.abscisse + abscisse >= mat.size()) ||
        (ordonnee < 0 && positionJoueur.ordonnee == 0) ||
        (ordonnee > 0 && positionJoueur.ordonnee + ordonnee >= mat[0].size()))
    {
        return;
    }

    // Blocage si la case est un mur
    if (mat[positionJoueur.abscisse + abscisse][positionJoueur.ordonnee + ordonnee] == params.symboleMur)
    {
        return;
    }

    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleVide;
    positionJoueur.abscisse += abscisse;
    positionJoueur.ordonnee += ordonnee;
    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleJoueur;
}

void bougeJeton (matrice2D & mat, char deplacement, position & pos, const position & posDrapeau, ushort & nbCoup, const parametres & params)
{
    while(pos.abscisse != posDrapeau.abscisse || pos.ordonnee != posDrapeau.ordonnee)
    {
        clearScreen();
        afficheMatrice2D(mat,params);
        cout<<"saisir un deplacement (a z e s) : ";
        position avant = pos;
        deplacement = getch();
        if (tolower(deplacement)==params.toucheHaut)
            updateMat(mat,pos,0,-1,params);
        if (tolower(deplacement)==params.toucheGauche)
            updateMat(mat,pos,-1,0,params);
        if (tolower(deplacement)==params.toucheDroite)
            updateMat(mat,pos,1,0,params);
        if (tolower(deplacement)==params.toucheBas)
            updateMat(mat,pos,0,1,params);
        if (pos.abscisse != avant.abscisse || pos.ordonnee != avant.ordonnee)
            nbCoup+=1;
    }
    clearScreen();
    afficheMatrice2D(mat,params);

    cout <<nbCoup;
}

// Fonction POSIX pour lire un caractère sans Entrée et sans l'afficher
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

void initParams(parametres & params, const string & nomFichierConfig){
    map<string, char> config = chargerConfigYAML(nomFichierConfig, kConfigDefaut);

    params.toucheHaut     = config["toucheHaut"];
    params.toucheBas      = config["toucheBas"];
    params.toucheGauche   = config["toucheGauche"];
    params.toucheDroite   = config["toucheDroite"];
    params.symboleJoueur  = config["symboleJoueur"];
    params.symboleDrapeau = config["symboleDrapeau"];
    params.symboleMur     = config["symboleMur"];
    params.symboleVide    = config["symboleVide"];
}