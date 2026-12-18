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

void updateMat(matrice2D & mat, position & positionJoueur,const position & posDrapeau, int ordonnee, int abscisse, const parametres & params)
{
    if ((abscisse < 0 && positionJoueur.abscisse == 0) ||
        (abscisse > 0 && positionJoueur.abscisse + abscisse >= mat.size()) ||
        (ordonnee < 0 && positionJoueur.ordonnee == 0) ||
        (ordonnee > 0 && positionJoueur.ordonnee + ordonnee >= mat[0].size()))
    {
        return; //ne bouge pas si en dehors du labyrihte
    }

    char caseCible = mat[positionJoueur.abscisse + abscisse][positionJoueur.ordonnee + ordonnee];
    bool cibleEstDrapeau = (positionJoueur.abscisse + abscisse == posDrapeau.abscisse && positionJoueur.ordonnee + ordonnee == posDrapeau.ordonnee);

    // Blocage si la case est un mur
    if (caseCible == params.symboleMur ||
        (!cibleEstDrapeau && (caseCible == params.symboleJoueur || caseCible == params.symboleJoueur2)))   //fonction en travaux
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
            updateMat(mat,pos,posDrapeau,0,-1,params);
        if (tolower(deplacement)==params.toucheGauche)
            updateMat(mat,pos,posDrapeau,-1,0,params);
        if (tolower(deplacement)==params.toucheDroite)
            updateMat(mat,pos,posDrapeau,1,0,params);
        if (tolower(deplacement)==params.toucheBas)
            updateMat(mat,pos,posDrapeau,0,1,params);
        if (pos.abscisse != avant.abscisse || pos.ordonnee != avant.ordonnee)
            nbCoup+=1;
    }
    clearScreen();
    afficheMatrice2D(mat,params);

    cout <<nbCoup;
}

void bougeJetonMulti (matrice2D & mat, char deplacement, position & pos, position & pos2, const position & posDrapeau, ushort & nbCoup, ushort & nbCoup2, const parametres & params)
{
    while((pos.abscisse != posDrapeau.abscisse || pos.ordonnee != posDrapeau.ordonnee) || (pos2.abscisse != posDrapeau.abscisse || pos2.ordonnee != posDrapeau.ordonnee))
    {
        clearScreen();
        parametres params2 = params;
        params2.symboleJoueur  = params.symboleJoueur2;
        params2.symboleJoueur2 = params.symboleJoueur;
        afficheMatrice2D(mat,params);
        cout<<"saisir un deplacement (a z e s) : ";
        position avant = pos;
        position avant2 = pos2;
        deplacement = getch();
        if (tolower(deplacement)==params.toucheHaut)
            updateMat(mat,pos,posDrapeau,0,-1,params);
        if (tolower(deplacement)==params.toucheGauche)
            updateMat(mat,pos,posDrapeau,-1,0,params);
        if (tolower(deplacement)==params.toucheDroite)
            updateMat(mat,pos,posDrapeau,1,0,params);
        if (tolower(deplacement)==params.toucheBas)
            updateMat(mat,pos,posDrapeau,0,1,params);
        if (pos.abscisse != avant.abscisse || pos.ordonnee != avant.ordonnee)
            nbCoup+=1;

        if (tolower(deplacement)==params2.toucheHaut2)
            updateMat(mat,pos2,posDrapeau,0,-1,params2);
        if (tolower(deplacement)==params2.toucheGauche2)
            updateMat(mat,pos2,posDrapeau,-1,0,params2);
        if (tolower(deplacement)==params2.toucheDroite2)
            updateMat(mat,pos2,posDrapeau,1,0,params2);
        if (tolower(deplacement)==params2.toucheBas2)
            updateMat(mat,pos2,posDrapeau,0,1,params2);
        if (pos2.abscisse != avant2.abscisse || pos2.ordonnee != avant2.ordonnee)
            nbCoup2+=1;
    }
    clearScreen();
    afficheMatrice2D(mat,params);

    cout << "nombre de coups joueur " << params.symboleJoueur << " : " << nbCoup << endl << "nombre de coups joueur " << params.symboleJoueur2 << " : " << nbCoup2 << endl;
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
    params.toucheHaut2     = config["toucheHaut2"];
    params.toucheBas2      = config["toucheBas2"];
    params.toucheGauche2   = config["toucheGauche2"];
    params.toucheDroite2   = config["toucheDroite2"];
    params.symboleJoueur2  = config["symboleJoueur2"];
}