// ============================================================================
// ETAPE 1 : Programme de gestion de mangas (Approche Procedurale / Structuree)
// Objectif : Corriger les erreurs de compilation/execution et structurer le code
//            avec une structure (struct) et des fonctions simples.
// ============================================================================

#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // Pour std::swap lors du tri

using namespace std;

// Structure de donnees simple (pas encore de classe POO avant l'Etape 3)
struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};

// Affiche la liste complete des mangas (passage par reference constante pour eviter la copie)
void afficherCatalogue(const vector<Manga>& liste) {
    cout << "\n--- CATALOGUE DES MANGAS ---\n";
    if (liste.empty()) {
        cout << "Aucun manga dans la bibliotheque.\n";
        return;
    }
    for (size_t i = 0; i < liste.size(); i++) {
        cout << "ID: " << liste[i].id
             << " | Titre: " << liste[i].titre
             << " | Chapitres: " << (liste[i].chapitres == 0 ? "Inconnu" : to_string(liste[i].chapitres))
             << " | Score: " << liste[i].score << "/10\n";
    }
}

// Ajoute un nouveau manga dans le vecteur (passage par reference modifiable)
void ajouterManga(vector<Manga>& liste) {
    Manga nouveau;
    cout << "ID du manga : ";
    cin >> nouveau.id;
    cin.ignore(); // Vide le tampon clavier avant getline

    // Verification d'unicite de l'ID
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i].id == nouveau.id) {
            cout << "[Erreur] Cet ID existe deja !\n";
            return;
        }
    }

    cout << "Titre : ";
    getline(cin, nouveau.titre);
    cout << "Nombre de chapitres (0 si inconnu) : ";
    cin >> nouveau.chapitres;
    cout << "Score (sur 10) : ";
    cin >> nouveau.score;

    liste.push_back(nouveau);
    cout << "Manga ajoute avec succes !\n";
}

// Recherche un manga par mot-cle dans le titre
void rechercherManga(const vector<Manga>& liste) {
    string motCle;
    cout << "Entrez le titre recherche : ";
    cin.ignore();
    getline(cin, motCle);

    bool trouve = false;
    for (size_t i = 0; i < liste.size(); i++) {
        if (liste[i].titre.find(motCle) != string::npos) {
            cout << "Trouve -> ID: " << liste[i].id << " | " << liste[i].titre
                 << " (Score: " << liste[i].score << ")\n";
            trouve = true;
        }
    }
    if (!trouve) {
        cout << "Aucun manga correspondant trouve.\n";
    }
}

// Trie les mangas par score decroissant (tri a bulles corrige)
void trierParScore(vector<Manga>& liste) {
    for (size_t i = 0; i < liste.size(); i++) {
        for (size_t j = 0; j + 1 < liste.size() - i; j++) {
            if (liste[j].score < liste[j + 1].score) {
                swap(liste[j], liste[j + 1]);
            }
        }
    }
    cout << "Catalogue trie par score decroissant.\n";
}

int main() {
    // Initialisation des donnees en memoire
    vector<Manga> catalogue = {
        {1, "Monster", 162, 9.15},
        {2, "Berserk", 0, 9.47},
        {3, "Vagabond", 327, 9.24}
    };

    int choix = -1;
    while (choix != 0) {
        cout << "\n=== MENU PRINCIPAL (ETAPE 1 - PROCEDURAL) ===\n";
        cout << "1. Afficher le catalogue\n";
        cout << "2. Ajouter un manga\n";
        cout << "3. Rechercher un manga\n";
        cout << "4. Trier par score\n";
        cout << "0. Quitter\n";
        cout << "Votre choix : ";

        // Protection contre les saisies non numeriques
        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entree invalide. Veuillez saisir un chiffre.\n";
            choix = -1;
            continue;
        }

        switch (choix) {
            case 1: afficherCatalogue(catalogue); break;
            case 2: ajouterManga(catalogue); break;
            case 3: rechercherManga(catalogue); break;
            case 4: trierParScore(catalogue); break;
            case 0: cout << "Au revoir !\n"; break;
            default: cout << "Option inconnue.\n"; break;
        }
    }
    return 0;
}