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
#include "nlohmann/json.hpp"
using json = nlohmann::json;
using namespace std;

bool Bibliotheque::modifierManga(int id, const string& nouveauTitre, int nouveauxChapitres, double nouveauScore) {
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i].getId() == id) {
            liste[i] = Manga(id, nouveauTitre, nouveauxChapitres, nouveauScore);
            return true;
        }
    }
    return false;
}

void Bibliotheque::ajouterManga(const Manga& m) {
    liste.push_back(m);
}
void Bibliotheque::afficherTop5() {
    trieParScore();
    int limite = (liste.size() < 5) ? liste.size() : 5;
    cout << "\n--- TOP " << limite << " MANGAS ---\n";
    for (int i = 0; i < limite; i++) {
        cout << (i + 1) << ". ";
        liste[i].afficherInformations();
    }
}

void Bibliotheque::consulterDetails(int id) const {
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i].getId() == id) {
            cout << "\n--- DETAILS DU MANGA ---\n";
            cout << "ID        : " << liste[i].getId() << endl;
            cout << "Titre     : " << liste[i].getTitre() << endl;
            cout << "Chapitres : " << liste[i].getChapitres() << endl;
            cout << "Score     : " << liste[i].getScore() << endl;
            return;
        }
    }
    cout << "Aucun manga trouve avec l'ID " << id << ".\n";
}
void Bibliotheque::chargerJSON(string nomFichier) {
    ifstream fichier(nomFichier);
    if (!fichier.is_open()) {
        cout << "Erreur d'ouverture du fichier : " << nomFichier << endl;
        return;
    }

    try {
        json donnees = json::parse(fichier);
        liste.clear();

        if (!donnees.contains("data") || !donnees["data"].is_array()) {
            cout << "Erreur : le tableau 'data' est absent ou invalide." << endl;
            return;
        }

        int ignores = 0;
        for (const auto& item : donnees["data"]) {
            if (!item.is_object()) {
                ignores++;
                continue;
            }

            if (!item.contains("mal_id") || !item["mal_id"].is_number_integer()) {
                cout << "[Validation] Manga ignore : 'mal_id' absent ou invalide." << endl;
                ignores++;
                continue;
            }
            int id = item["mal_id"].get<int>();

            string titre = "Titre inconnu";
            if (item.contains("title") && item["title"].is_string() && !item["title"].get<string>().empty()) {
                titre = item["title"].get<string>();
            }

            int chapitres = 0;
            if (item.contains("chapters") && !item["chapters"].is_null()) {
                if (item["chapters"].is_number_integer()) {
                    chapitres = item["chapters"].get<int>();
                } else {
                    cout << "[Validation] '" << titre << "' : 'chapters' invalide (mis a 0)." << endl;
                }
            }

            double score = 0.0;
            if (item.contains("score") && !item["score"].is_null()) {
                if (item["score"].is_number()) {
                    score = item["score"].get<double>();
                } else {
                    cout << "[Validation] '" << titre << "' : 'score' invalide (mis a 0.0)." << endl;
                }
            }

            liste.push_back(Manga(id, titre, chapitres, score));
        }

        cout << "Chargement JSON termine : " << liste.size() << " mangas charges";
        if (ignores > 0) cout << " (" << ignores << " ignores)";
        cout << "." << endl;

    } catch (const json::parse_error& e) {
        cout << "Erreur de syntaxe JSON : " << e.what() << endl;
    } catch (const json::exception& e) {
        cout << "Erreur JSON : " << e.what() << endl;
    }

    fichier.close();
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


#include <algorithm>
#include <cctype>

// ... dans Bibliotheque::rechercherParTitre :
void Bibliotheque::rechercherParTitre(const string& motCle) const {
    string motMin = motCle;
    for (char& c : motMin) c = tolower(static_cast<unsigned char>(c));

    bool trouve = false;
    for (size_t i = 0; i < liste.size(); i++) {
        string titreMin = liste[i].getTitre();
        for (char& c : titreMin) c = tolower(static_cast<unsigned char>(c));

        if (titreMin.find(motMin) != string::npos) {
            liste[i].afficherInformations();
            trouve = true;
        }
    }
    if (!trouve) {
        cout << "Aucun manga trouve pour : " << motCle << endl;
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

bool Bibliotheque::supprimerManga(int id) {
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i].getId() == id) {
            liste.erase(liste.begin() + i);
            return true;
        }
    }
    return false;
}




