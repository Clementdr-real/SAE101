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

void respawnSiMort(matrice2D & mat, position & pos, const position & depart, ushort & vies, ushort & malus, char symbole, const parametres & params)
{
    if (vies == 0)
    {
        mat[pos.abscisse][pos.ordonnee] = params.symboleVide;
        pos = depart;
        mat[pos.abscisse][pos.ordonnee] = symbole;
        vies = 3;
        malus+=30;
    }
}

void updateMat(matrice2D & mat, position & positionJoueur,const position & posDrapeau, int ordonnee, int abscisse, ushort & malus, ushort & lives, const parametres & params)
{
    if (positionJoueur.abscisse == posDrapeau.abscisse && positionJoueur.ordonnee == posDrapeau.ordonnee)
    {
        return;
    }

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
    if (caseCible == params.symboleMur ||(!cibleEstDrapeau && (caseCible == params.symboleJoueur || caseCible == params.symboleJoueur2)))
    {
        return;
    }
    else if (caseCible == params.symboleGarde){
        if (rand()%100+1>=70){ //70% de chances de gagner si il attaque un garde
            malus+=10;
            lives-=1;
            return;
            }
    }
    else if(caseCible == params.symboleHeal){
        lives+=1;
    }
    else if(caseCible == params.symboleBonus){
        malus=0;
    }

    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleVide;
    positionJoueur.abscisse += abscisse;
    positionJoueur.ordonnee += ordonnee;
    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = params.symboleJoueur; //enleve le precedent symbole du joueur dans le jeu et en ajoute un nouveau a l'endroit ou il s'est deplacé
}

void avancerCycle(cycleJourNuit & cycle)
{
    ++cycle.nbTours;
    if (cycle.nbTours % kDureeCycle == 0)
        cycle.estJour = !cycle.estJour;
    //a chaque fois qu on l appel elle va ajouter 1 a nbTour et si on peux le modulo par la duree du cycle qu on veux bah on met l'inverse de jour
}

void deplacerGardes(matrice2D & grille, const parametres & params){
    vector<position> gardes;
    for (unsigned i=0; i < grille.size(); ++i) // i et j en unsigned pour etre du meme type que les valeurs de la struct position
        for (unsigned j=0; j < grille[i].size(); ++j) //on parcour toute la grille case par case
            if (grille[i][j] == params.symboleGarde) //si il ya un garde sur la case
                gardes.push_back({i, j});  //on ajoute leurs positions a la fin du vecteur

    for (size_t i=0; i<gardes.size(); ++i)
    {
        unsigned ligne = gardes[i].abscisse;    // position actuelle du garde
        unsigned col = gardes[i].ordonnee;

        int direction = rand() % 4;
        if (direction == 0) ligne = ligne - 1;        // haut
        if (direction == 1) ligne = ligne + 1;        // bas
        if (direction == 2) col = col - 1;            // gauche
        if (direction == 3) col = col + 1;            // droite

        // on bouge seulement si la case est dans le labyrinthe et vide
        if (ligne < grille.size() && col < grille[0].size() && grille[ligne][col] == params.symboleVide)
        {
            grille[ligne][col] = params.symboleGarde;                                 // nouvelle case
            grille[gardes[i].abscisse][gardes[i].ordonnee] = params.symboleVide;      // ancienne case
        }
    }
}

void bougeJeton (matrice2D & mat, char deplacement, char & choix, position & pos, const position & posDrapeau, players & joueurs, const parametres & params)
{
    const position depart = pos;
    cycleJourNuit cycle;
    while(pos.abscisse != posDrapeau.abscisse || pos.ordonnee != posDrapeau.ordonnee)
    {
        clearScreen();
        afficheMatrice2D(mat, joueurs, params, choix, cycle, pos, pos);;
        cout<<"saisir un deplacement (z q s d) : ";
        position avant = pos;
        deplacement = getch();
        if (tolower(deplacement)==params.toucheHaut)
            updateMat(mat,pos,posDrapeau,0,-1, joueurs.J1malus, joueurs.J1lives,params);
        if (tolower(deplacement)==params.toucheGauche)
            updateMat(mat,pos,posDrapeau,-1,0,joueurs.J1malus, joueurs.J1lives,params);
        if (tolower(deplacement)==params.toucheDroite)
            updateMat(mat,pos,posDrapeau,1,0,joueurs.J1malus, joueurs.J1lives,params);
        if (tolower(deplacement)==params.toucheBas)
            updateMat(mat,pos,posDrapeau,0,1,joueurs.J1malus, joueurs.J1lives,params);
        if (pos.abscisse != avant.abscisse || pos.ordonnee != avant.ordonnee)
        {
            joueurs.J1coups += 1;
            avancerCycle(cycle);
            deplacerGardes(mat, params);
        }
        respawnSiMort(mat, pos, depart, joueurs.J1lives, joueurs.J1malus, params.symboleJoueur, params);
    }
    clearScreen();
    afficheMatrice2D(mat, joueurs, params, choix, cycle, pos, pos);;
    joueurs.J1score=joueurs.J1coups+joueurs.J1malus; // calcule le score en additionnant les malus au coups
    cout << "score du joueur : " << joueurs.J1score;
}

void bougeJetonMulti (matrice2D & mat, char deplacement, char & choix, position & pos, position & pos2, const position & posDrapeau, players & joueurs, const parametres & params)
{
    const position depart = pos;
    const position depart2 = pos2;
    cycleJourNuit cycle;
    while((pos.abscisse != posDrapeau.abscisse || pos.ordonnee != posDrapeau.ordonnee) || (pos2.abscisse != posDrapeau.abscisse || pos2.ordonnee != posDrapeau.ordonnee))
    {
        clearScreen();
        parametres params2 = params;
        params2.symboleJoueur  = params.symboleJoueur2;
        params2.symboleJoueur2 = params.symboleJoueur;
        afficheMatrice2D(mat, joueurs, params, choix, cycle, pos, pos2);;
        cout<<"saisir un deplacement (z q s d) pour J1 et (o k l m) pour J2 : ";
        position avant = pos;
        position avant2 = pos2;
        deplacement = getch();
        if (tolower(deplacement)==params.toucheHaut)
            updateMat(mat,pos,posDrapeau,0,-1,joueurs.J1malus, joueurs.J1lives,params);
        if (tolower(deplacement)==params.toucheGauche)
            updateMat(mat,pos,posDrapeau,-1,0,joueurs.J1malus, joueurs.J1lives,params);
        if (tolower(deplacement)==params.toucheDroite)
            updateMat(mat,pos,posDrapeau,1,0,joueurs.J1malus, joueurs.J1lives,params);
        if (tolower(deplacement)==params.toucheBas)
            updateMat(mat,pos,posDrapeau,0,1,joueurs.J1malus, joueurs.J1lives,params);
        if (pos.abscisse != avant.abscisse || pos.ordonnee != avant.ordonnee){
            joueurs.J1coups+=1;
            avancerCycle(cycle);
            deplacerGardes(mat, params);
        }
        if (tolower(deplacement)==params2.toucheHaut2)
            updateMat(mat,pos2,posDrapeau,0,-1,joueurs.J2malus, joueurs.J2lives,params2);
        if (tolower(deplacement)==params2.toucheGauche2)
            updateMat(mat,pos2,posDrapeau,-1,0,joueurs.J2malus, joueurs.J2lives,params2);
        if (tolower(deplacement)==params2.toucheDroite2)
            updateMat(mat,pos2,posDrapeau,1,0,joueurs.J2malus, joueurs.J2lives,params2);
        if (tolower(deplacement)==params2.toucheBas2)
            updateMat(mat,pos2,posDrapeau,0,1,joueurs.J2malus, joueurs.J2lives,params2);
        if (pos2.abscisse != avant2.abscisse || pos2.ordonnee != avant2.ordonnee)
        {
            joueurs.J2coups += 1;
            avancerCycle(cycle);
            deplacerGardes(mat, params);
        }
        respawnSiMort(mat, pos,  depart,  joueurs.J1lives, joueurs.J1malus, params.symboleJoueur,  params);
        respawnSiMort(mat, pos2, depart2, joueurs.J2lives,joueurs.J2malus, params.symboleJoueur2, params);
    }

    clearScreen();
    afficheMatrice2D(mat, joueurs, params, choix, cycle, pos, pos2);;
    joueurs.J1score=joueurs.J1coups+joueurs.J1malus;    //calcule les scores en fonction des coups et malus de chaque joueurs
    joueurs.J2score=joueurs.J2coups+joueurs.J2malus;
    cout << "score du joueur " << params.symboleJoueur << " : " << joueurs.J1score << endl << "score du joueur " << params.symboleJoueur2 << " : " << joueurs.J2score << endl;
}

// Fonction POSIX de M. Casali pour lire un caractère sans Entrée et sans l'afficher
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

void resetPlayers(players & joueurs){ //fonction utile pour ne pas garder les scores vies coups etc des joueurs entre 2 parties
    joueurs.J1coups=0;
    joueurs.J1malus=0;
    joueurs.J1lives=3;
    joueurs.J1score=0;

    joueurs.J2coups=0;
    joueurs.J2malus=0;
    joueurs.J2lives=3;
    joueurs.J2score=0;
}

