#include "Manga.h"
#include "Bibliotheque.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstddef>
#include <fstream>
#include <cctype>
#include <sstream>
using namespace std;
void Bibliotheque::chargerJSON(string nomFichier) {
    ifstream fichier(nomFichier);
    if (!fichier.is_open()) {
        cout << "Erreur d'ouverture du fichier : " << nomFichier << endl;
        return;
    }

   
    auto nettoyerNombre = [](string s) {
        string propre = "";
        for (char c : s) {
            if (isdigit(c) || c == '.' || c == '-') {
                propre += c;
            }
        }
        return propre;
    };

    string ligne;
    while (getline(fichier, ligne)) {
        if (ligne.find("\"mal_id\"") == string::npos) continue;

        string idStr = nettoyerNombre(valeur(ligne, "mal_id"));
        string titre = valeur(ligne, "title");
        string chapStr = nettoyerNombre(valeur(ligne, "chapters"));
        string scoreStr = nettoyerNombre(valeur(ligne, "score"));

        int id = idStr.empty() ? 0 : stoi(idStr);
        int chapitres = chapStr.empty() ? 0 : stoi(chapStr);
        double score = scoreStr.empty() ? 0.0 : stod(scoreStr);

        liste.push_back(Manga(id, titre, chapitres, score));
    }
    fichier.close();
}
string Bibliotheque::valeur(string obj, string cle){
    string motif = "\"" + cle + "\":";
	size_t p = obj.find(motif);

	if (p == string::npos)
		return "";

	p += motif.size();

	while (p < obj.size() && isspace(
	            static_cast<unsigned char>(obj[p]))) {
		p++;
	}

	if (p >= obj.size())
		return "";

	// Chaîne de caractères
	if (obj[p] == '"') {
		size_t fin = obj.find('"', p + 1);

		if (fin == string::npos)
			return "";

		return obj.substr(p + 1, fin - p - 1);
	}

	// Nombre ou null
	size_t fin = obj.find_first_of(",}", p);

	if (fin == string::npos)
		return "";

	return obj.substr(p, fin - p);
    

}
//on implement les fonctions pour trier 
void Bibliotheque::trieParID(){ 
    for(size_t i=0; i< liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].getId()> liste[j].getId()){
               swap(liste[i],liste[j]);  
            }
           
        }
    }
}

void Bibliotheque::trieParTitre(){
    for(size_t i=0;i<liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].getTitre()>liste[j].getTitre()){
                swap(liste[i],liste[j]);
            }
        }
    }
}


void Bibliotheque::trieParChapitre(){

    for(size_t i=0;i<liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].getChapitres()> liste[j].getChapitres()){
                swap(liste[i],liste[j]);
            }
        }
    }
}


void Bibliotheque::trieParScore(){
     for(size_t i=0; i< liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].getScore()> liste[j].getScore()){
               swap(liste[i],liste[j]);  
            }
           
        }
    }
}

void Bibliotheque::afficheTous(){
    if(liste.empty()){
        cout<<"Y a aucune manga dans la bibliotheque"<<endl;
        return ;
    }
    for(size_t i=0; i< liste.size();i++){
        cout<<" | ID:"<<liste[i].getId()
            <<" | TITRE:"<<liste[i].getTitre()
            <<" | CHAPITRE:"<<liste[i].getChapitres()
            <<" | SCORE:"<<liste[i].getScore()<<endl;
    }
}


