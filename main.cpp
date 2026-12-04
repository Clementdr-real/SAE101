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

const unsigned kReset   (0);
const unsigned kNoir    (30);
const unsigned kRouge   (31);
const unsigned kVert    (32);
const unsigned kJaune   (33);
const unsigned kBleu    (34);
const unsigned kMagenta (35);
const unsigned kCyan    (36);

void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}

typedef vector <char> ligne;
typedef vector <ligne> matrice2D;
struct position {
    unsigned abscisse; // Représente la LIGNE
    unsigned ordonnee; // Représente la COLONNE
};

const char kSymboleJoueur1 = 'X';
const char kSymboleArrivee = 'O';
const char kVide           = ' ';
const char kMur            = '#';

bool estValide(int lignePos, int colPos, unsigned nbLignes, unsigned nbColonnes) {
    return (lignePos > 0 && lignePos < static_cast<int>(nbLignes) - 1 &&
            colPos > 0 && colPos < static_cast<int>(nbColonnes) - 1);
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

// Ajout de positionJoueur et posDrapeau en paramètres par référence
void genererLabyrinthe(matrice2D& labyrinthe, unsigned nbLignes, unsigned nbColonnes,
                       position & positionJoueur, position & posDrapeau) {
    labyrinthe.assign(nbLignes, ligne(nbColonnes, kMur));

    std::random_device generateurMateriel;
    std::mt19937 moteurAleatoire(generateurMateriel());

    const int deltaLigne[4] = {-2, 2, 0, 0};
    const int deltaCol[4]   = {0, 0, -2, 2};

    // Départ en ligne 1, colonne 1
    position depart = {1, 1};
    labyrinthe[depart.abscisse][depart.ordonnee] = kVide;

    std::stack<position> pile;
    pile.push(depart);

    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        std::shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleLigne = static_cast<int>(actuelle.abscisse) + deltaLigne[dir];
            int nouvelleCol   = static_cast<int>(actuelle.ordonnee) + deltaCol[dir];

            if (estValide(nouvelleLigne, nouvelleCol, nbLignes, nbColonnes) &&
                labyrinthe[nouvelleLigne][nouvelleCol] == kMur) {

                unsigned murLigne = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaLigne[dir] / 2);
                unsigned murCol   = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaCol[dir] / 2);

                labyrinthe[murLigne][murCol] = kVide;

                position suivante = {
                    static_cast<unsigned>(nouvelleLigne),
                    static_cast<unsigned>(nouvelleCol)
                };
                labyrinthe[suivante.abscisse][suivante.ordonnee] = kVide;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        if (!aAvance) {
            pile.pop();
        }
    }

    // Placement et sauvegarde de la position du joueur
    positionJoueur.abscisse = 0;
    positionJoueur.ordonnee = 1;
    labyrinthe[positionJoueur.abscisse][positionJoueur.ordonnee] = kSymboleJoueur1;

    // Placement et sauvegarde de la position de sortie
    for (int col = static_cast<int>(nbColonnes) - 2; col >= 1; --col) {
        if (labyrinthe[nbLignes - 2][col] == kVide) {
            posDrapeau.abscisse = nbLignes - 1;
            posDrapeau.ordonnee = static_cast<unsigned>(col);
            labyrinthe[posDrapeau.abscisse][posDrapeau.ordonnee] = kSymboleArrivee;
            break;
        }
    }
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

void updateMat(matrice2D & mat, position & positionJoueur, int ordonnee, int abscisse)
{
    if ((abscisse < 0 && positionJoueur.abscisse == 0) ||
        (abscisse > 0 && positionJoueur.abscisse + abscisse >= mat.size()) ||
        (ordonnee < 0 && positionJoueur.ordonnee == 0) ||
        (ordonnee > 0 && positionJoueur.ordonnee + ordonnee >= mat[0].size()))
    {
        return;
    }

    // Blocage si la case est un mur
    if (mat[positionJoueur.abscisse + abscisse][positionJoueur.ordonnee + ordonnee] == kMur)
    {
        return;
    }

    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = kVide;
    positionJoueur.abscisse += abscisse;
    positionJoueur.ordonnee += ordonnee;
    mat[positionJoueur.abscisse][positionJoueur.ordonnee] = kSymboleJoueur1;
}

void bougeJeton (matrice2D & mat, char deplacement, position & pos, const position & posDrapeau, ushort & nbCoup)
{
    while(pos.abscisse != posDrapeau.abscisse || pos.ordonnee != posDrapeau.ordonnee)
    {
        clearScreen();
        afficheMatrice2D(mat);
        cout<<"saisir un deplacement (a z e s) : ";
        deplacement = getch();
        if (deplacement=='z' || deplacement=='Z')
            updateMat(mat,pos,0,-1);
        if (deplacement=='q' || deplacement=='Q')
            updateMat(mat,pos,-1,0);
        if (deplacement=='d' || deplacement=='D')
            updateMat(mat,pos,1,0);
        if (deplacement=='s' || deplacement=='S')
            updateMat(mat,pos,0,1);
        nbCoup+=1;
    }
    clearScreen();
    afficheMatrice2D(mat);
    cout <<nbCoup;
}

int main()
{
    matrice2D grille;
    position positionJoueur;
    position posDrapeau;
    char deplacement=' ';
    ushort tours = 0;

    genererLabyrinthe(grille, 15, 50, positionJoueur, posDrapeau);
    bougeJeton(grille, deplacement, positionJoueur, posDrapeau, tours);
    return 0;
}
