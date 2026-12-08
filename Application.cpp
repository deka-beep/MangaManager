#include "Application.h"
#include <iostream>
#include <limits>

using namespace std;

int Application::lireEntier(const string& message) {
    int valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valeur;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Erreur : veuillez entrer un nombre valide.\n";
    }
}

void Application::afficherMenu() const {
    cout << "\n========================================\n";
    cout << " MANGA MANAGER\n";
    cout << "========================================\n";
    cout << "1. Afficher tous les mangas\n";
    cout << "2. Rechercher un manga\n";
    cout << "3. Top 5\n";
    cout << "4. Trier les mangas\n";
    cout << "5. Consulter les details\n";
    cout << "6. Ajouter / modifier / supprimer\n";
    cout << "9. Parametres\n";
    cout << "0. Quitter\n";
}

void Application::sousMenuRecherche() {
    cout << "\n--- Sous-menu Recherche & Filtrage ---\n";
    cout << "1. Rechercher par titre\n";
    cout << "2. Rechercher par ID\n";
    cout << "3. Filtrer par score minimum\n";
    cout << "0. Retour\n";
    int choix = lireEntier("Votre choix : ");

    if (choix == 1) {
        string motCle;
        cout << "Entrez le titre a rechercher : ";
        getline(cin, motCle);
        biblio.rechercherParTitre(motCle);
    } else if (choix == 2) {
        int id = lireEntier("Entrez l'ID : ");
        biblio.consulterDetails(id);
    } else if (choix == 3) {
        double scoreMin;
        cout << "Score minimum (ex: 8.5) : ";
        if (cin >> scoreMin) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            biblio.filtrerParScoreMin(scoreMin);
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Score invalide.\n";
        }
    }
}
void Application::sousMenuTri() {
    cout << "\n--- Sous-menu Tri ---\n";
    cout << "1. Trier par ID\n";
    cout << "2. Trier par titre\n";
    cout << "3. Trier par chapitres\n";
    cout << "4. Trier par score\n";
    cout << "0. Retour\n";
    int choix = lireEntier("Votre choix : ");

    if (choix == 1) biblio.trieParID();
    else if (choix == 2) biblio.trieParTitre();
    else if (choix == 3) biblio.trieParChapitre();
    else if (choix == 4) biblio.trieParScore();
    else return;

    biblio.afficheTous();
}

void Application::sousMenuGestion() {
    cout << "\n--- Gestion des mangas ---\n";
    cout << "1. Ajouter un manga\n";
    cout << "2. Modifier un manga\n";
    cout << "3. Supprimer un manga\n";
    cout << "0. Retour\n";
    int choix = lireEntier("Votre choix : ");

    if (choix == 1) {
        int id = lireEntier("ID : ");
        string titre;
        cout << "Titre : ";
        getline(cin, titre);
        int chapitres = lireEntier("Chapitres : ");
        double score;
        cout << "Score : ";
        while (!(cin >> score)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Erreur, entrez un score valide : ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        biblio.ajouterManga(Manga(id, titre, chapitres, score));
        cout << "Manga ajoute avec succes !\n";
    } else if (choix == 2) {
        int id = lireEntier("ID du manga a modifier : ");
        string titre;
        cout << "Nouveau titre : ";
        getline(cin, titre);
        int chapitres = lireEntier("Nouveaux chapitres : ");
        double score;
        cout << "Nouveau score : ";
        while (!(cin >> score)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Erreur, entrez un score valide : ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (biblio.modifierManga(id, titre, chapitres, score)) {
            cout << "Manga modifie avec succes !\n";
        } else {
            cout << "ID introuvable.\n";
        }
    } else if (choix == 3) {
        int id = lireEntier("ID du manga a supprimer : ");
        if (biblio.supprimerManga(id)) {
            cout << "Manga supprime avec succes !\n";
        } else {
            cout << "ID introuvable.\n";
        }
    }
}

void Application::sousMenuParametres() {
    cout << "\n--- Parametres ---\n";
    cout << "Fichier actif : " << fichierActuel << "\n";
    cout << "1. Recharger le fichier JSON\n";
    cout << "2. Changer le nom du fichier JSON\n";
    cout << "0. Retour\n";
    int choix = lireEntier("Votre choix : ");

    if (choix == 1) {
        biblio.chargerJSON(fichierActuel);
    } else if (choix == 2) {
        cout << "Nouveau nom de fichier : ";
        getline(cin, fichierActuel);
        biblio.chargerJSON(fichierActuel);
    }
}

void Application::traiterChoix(int choix) {
    switch (choix) {
        case 1: biblio.afficheTous(); break;
        case 2: sousMenuRecherche(); break;
        case 3: biblio.afficherTop5(); break;
        case 4: sousMenuTri(); break;
        case 5: {
            int id = lireEntier("Entrez l'ID du manga : ");
            biblio.consulterDetails(id);

            int actionMedia;
            do {
                cout << "\n--- Actions Multimedia ---\n";
                cout << "1. Afficher la couverture (image)\n";
                cout << "2. Lire la bande-annonce (video)\n";
                cout << "0. Retour au menu principal\n";
                actionMedia = lireEntier("Votre choix : ");

                if (actionMedia == 1) {
                    biblio.ouvrirCouverture(id);
                } else if (actionMedia == 2) {
                    biblio.ouvrirBandeAnnonce(id);
                }
            } while (actionMedia != 0);
            break;
        }
        
        case 6: sousMenuGestion(); break;
        case 9: sousMenuParametres(); break;
        case 0: cout << "Au revoir !\n"; break;
        default: cout << "Choix hors plage. Veuillez reessayer.\n";
    }
}

void Application::executer() {
    biblio.chargerJSON(fichierActuel);
    int choix;
    do {
        afficherMenu();
        choix = lireEntier("Votre choix : ");
        traiterChoix(choix);
    } while (choix != 0);
}
