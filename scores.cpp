#include <vector>
#include <string>
#include <fstream>

#include "scores.h"
#include "type.h"

vector<score> chargerScores(const string & nomFichier){
    vector<score> classement;
    string pseudotmp;
    unsigned nbcoupstmp;
    string leveltmp;
    unsigned pos;
    ifstream fichier(nomFichier);

    if (!fichier){  //si la lecture echoue renvoie classement vide
        return classement;
    }
    else {
        string ligne;  //variable contenant la ligne en cours de lectures
        getline(fichier,ligne); //pour ignorer la 1ere ligne ou il y a écrit score:
        while(!fichier.eof()){  // tant qu on a pas atteint la fin du fichier
            getline(fichier,ligne);
            pos = ligne.find(':');
            pseudotmp = ligne.substr(pos+2); //extrait le reste de la ligne apres ": "
            getline(fichier,ligne);
            pos = ligne.find(':');
            nbcoupstmp = stoi(ligne.substr(pos+2)); //converti les caracteres apres ": " en unsigned
            getline(fichier,ligne);
            pos = ligne.find(':');
            leveltmp = ligne.substr(pos+2);
            score joueur={pseudotmp,nbcoupstmp,leveltmp};
            classement.push_back(joueur);
        }
    }
    return classement;
}

void ajouterScore (vector<score> & listeScores, const score & nouveauScore){
    listeScores.push_back(nouveauScore);
    score tmpScore;
    int j=0;
    for(size_t i=0;i<listeScores.size();++i) {
        tmpScore=listeScores[i];
        j=i;
        while(j>0 && listeScores[j-1].nbCoups > tmpScore.nbCoups) { // < et pas <= car si on met <= on echange aussi les joueurs ayant le meme score et si on ne les echange pas ils restent par ordre d'inscription en cas d'égalité
            listeScores[j]=listeScores[j-1];
            j=j-1;
        }
        listeScores[j]=tmpScore;
    }
    if (listeScores.size()>10)
        listeScores.resize(10);
}

bool sauvegarderScores (const string & nomFichier, const vector<score> & listeScores){
    ofstream fichier(nomFichier);
        if (!fichier.is_open()) { //si erreur dans l'ouverture on renvoie false
            return false;
        }
        else {
            fichier << "scores:" <<endl;
            for (size_t n = 0;n<listeScores.size()-1; ++n){
                fichier << "  - pseudo: " << listeScores[n].pseudo <<endl;
                fichier << "    nbCoups: " << listeScores[n].nbCoups <<endl;
                fichier << "    niveau: " << listeScores[n].niveau <<endl;
            }
            fichier << "  - pseudo: " << listeScores[listeScores.size()-1].pseudo <<endl;
            fichier << "    nbCoups: " << listeScores[listeScores.size()-1].nbCoups <<endl;
            fichier << "    niveau: " << listeScores[listeScores.size()-1].niveau;
        }
        return true;
}

