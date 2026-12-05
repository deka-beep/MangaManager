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
#include <algorithm>
#include "nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;

// --- 1. Chargement JSON ---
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

// --- 2. Gestion CRUD (Ajouter, Modifier, Supprimer) ---
void Bibliotheque::ajouterManga(const Manga& m) {
    liste.push_back(m);
}

bool Bibliotheque::modifierManga(int id, const string& nouveauTitre, int nouveauxChapitres, double nouveauScore) {
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i].getId() == id) {
            liste[i] = Manga(id, nouveauTitre, nouveauxChapitres, nouveauScore);
            return true;
        }
    }
    return false;
}

bool Bibliotheque::supprimerManga(int id) {
    // Idiome erase-remove_if de la STL (Etape 5)
    auto it = remove_if(liste.begin(), liste.end(), [id](const Manga& m) {
        return m.getId() == id;
    });
    if (it != liste.end()) {
        liste.erase(it, liste.end());
        return true;
    }
    return false;
}

// --- 3. Tris avec std::sort et lambdas (Etape 5) ---
void Bibliotheque::trieParID() {
    sort(liste.begin(), liste.end(), [](const Manga& a, const Manga& b) {
        return a.getId() < b.getId();
    });
}

void Bibliotheque::trieParTitre() {
    sort(liste.begin(), liste.end(), [](const Manga& a, const Manga& b) {
        return a.getTitre() < b.getTitre();
    });
}

void Bibliotheque::trieParScore() {
    // Score decroissant, puis titre alphabetique en cas d'egalite
    sort(liste.begin(), liste.end(), [](const Manga& a, const Manga& b) {
        if (a.getScore() != b.getScore()) {
            return a.getScore() > b.getScore();
        }
        return a.getTitre() < b.getTitre();
    });
}

void Bibliotheque::trieParChapitre() {
    // Chapitres inconnus (0) places explicitement a la fin, puis tri decroissant
    sort(liste.begin(), liste.end(), [](const Manga& a, const Manga& b) {
        if (a.getChapitres() == 0 && b.getChapitres() != 0) return false;
        if (a.getChapitres() != 0 && b.getChapitres() == 0) return true;
        if (a.getChapitres() != b.getChapitres()) {
            return a.getChapitres() > b.getChapitres();
        }
        return a.getTitre() < b.getTitre();
    });
}

// --- 4. Recherche, Filtrage et Affichage (Etape 5) ---
void Bibliotheque::rechercherParTitre(const string& motCle) const {
    string motMin = motCle;
    for (char& c : motMin) {
        c = tolower(static_cast<unsigned char>(c));
    }

    bool trouve = false;
    for (const auto& m : liste) {
        string titreMin = m.getTitre();
        for (char& c : titreMin) {
            c = tolower(static_cast<unsigned char>(c));
        }
        if (titreMin.find(motMin) != string::npos) {
            m.afficherInformations();
            trouve = true;
        }
    }
    if (!trouve) {
        cout << "Aucun manga trouve pour : " << motCle << endl;
    }
}

void Bibliotheque::filtrerParScoreMin(double scoreMin) const {
    bool trouve = false;
    cout << "\n--- Mangas avec un score >= " << scoreMin << " ---\n";
    for (const auto& m : liste) {
        if (m.getScore() >= scoreMin) {
            m.afficherInformations();
            trouve = true;
        }
    }
    if (!trouve) {
        cout << "Aucun manga n'atteint ce score.\n";
    }
}

void Bibliotheque::consulterDetails(int id) const {
    // Recherche par identifiant avec std::find_if
    auto it = find_if(liste.begin(), liste.end(), [id](const Manga& m) {
        return m.getId() == id;
    });

    if (it != liste.end()) {
        cout << "\n--- DETAILS DU MANGA ---\n";
        cout << "ID        : " << it->getId() << endl;
        cout << "Titre     : " << it->getTitre() << endl;
        cout << "Chapitres : " << (it->getChapitres() == 0 ? "Inconnu" : to_string(it->getChapitres())) << endl;
        cout << "Score     : " << it->getScore() << endl;
    } else {
        cout << "Aucun manga trouve avec l'ID " << id << ".\n";
    }
}

void Bibliotheque::afficherTop5() {
    trieParScore();
    int limite = min(static_cast<int>(liste.size()), 5);
    cout << "\n--- TOP " << limite << " MANGAS ---\n";
    for (int i = 0; i < limite; i++) {
        cout << (i + 1) << ". ";
        liste[i].afficherInformations();
    }
}

void Bibliotheque::afficheTous() {
    if (liste.empty()) {
        cout << "Y a aucun manga dans la bibliotheque" << endl;
        return;
    }
    for (size_t i = 0; i < liste.size(); i++) {
        liste[i].afficherInformations();
    }
}