// ============================================================================
// ETAPE 2 : Chargement dynamique depuis mangas.json (Approche Procedurale)
// Objectif : Remplacer les donnees en dur par la lecture d'un fichier JSON
//            en gerant les erreurs et les valeurs null (avant la POO).
// ============================================================================

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

// Structure procedurale (l'encapsulation en classe POO debute a l'Etape 3)
struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};

// Charge les mangas depuis le fichier JSON avec gestion des erreurs et des champs null
bool chargerDepuisJSON(const string& cheminFichier, vector<Manga>& liste) {
    ifstream fichier(cheminFichier);
    if (!fichier.is_open()) {
        cout << "[Erreur] Impossible d'ouvrir le fichier : " << cheminFichier << "\n";
        return false;
    }

    try {
        json donnees;
        fichier >> donnees;

        if (!donnees.contains("data") || !donnees["data"].is_array()) {
            cout << "[Erreur] Format JSON invalide : cle 'data' manquante.\n";
            return false;
        }

        liste.clear();
        for (const auto& item : donnees["data"]) {
            Manga m;
            m.id = item.value("mal_id", 0);
            m.titre = item.value("title", "Titre inconnu");

            // Gestion securisee de la valeur null pour les chapitres (ex: Berserk)
            if (item.contains("chapters") && item["chapters"].is_number_integer()) {
                m.chapitres = item["chapters"].get<int>();
            } else {
                m.chapitres = 0; // 0 signifie "En cours / Inconnu"
            }

            m.score = (item.contains("score") && item["score"].is_number())
                      ? item["score"].get<double>() : 0.0;

            liste.push_back(m);
        }
        cout << "[Succes] " << liste.size() << " mangas charges depuis " << cheminFichier << ".\n";
        return true;

    } catch (const exception& e) {
        cout << "[Erreur JSON] Echec de lecture : " << e.what() << "\n";
        return false;
    }
}

void afficherCatalogue(const vector<Manga>& liste) {
    cout << "\n--- CATALOGUE CHARGE DEPUIS JSON ---\n";
    for (size_t i = 0; i < liste.size(); i++) {
        cout << "ID: " << liste[i].id
             << " | Titre: " << liste[i].titre
             << " | Chapitres: " << (liste[i].chapitres == 0 ? "Inconnu" : to_string(liste[i].chapitres))
             << " | Score: " << liste[i].score << "/10\n";
    }
}

int main() {
    vector<Manga> catalogue;
    if (chargerDepuisJSON("mangas.json", catalogue)) {
        afficherCatalogue(catalogue);
    }
    return 0;
}