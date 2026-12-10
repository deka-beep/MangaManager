#include "Application.h"
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <nlohmann/json.hpp>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <conio.h>
#endif

using json = nlohmann::json;
using namespace std;
int Application::lireEntier(const string& message) {
#ifdef _WIN32
    while (true) {
        cout << message << flush;
        string ligne;
        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) { // Touche speciale (ex: F11)
                int ext = _getch();
                if (ext == 133) { // Code clavier de F11
                    cout << "\n";
                    basculerPleinEcranConsole();
                    cout << message << flush;
                }
            } else if (ch == 27) { // Touche Echap (Esc)
                cout << "\n";
                if (modePleinEcran) {
                    basculerPleinEcranConsole();
                } else {
                    cout << "[Raccourci Echap] Deja en mode fenetre (retour / annulation).\n";
                }
                cout << message << flush;
            } else if ((ch == 'q' || ch == 'Q') && ligne.empty()) {
                cout << "Q\nVoulez-vous vraiment quitter ? (o/n) : ";
                char rep = _getch();
                cout << rep << "\n";
                if (rep == 'o' || rep == 'O') {
                    return 0; // Retourne 0 pour quitter proprement
                }
                cout << message << flush;
            } else if (ch == '\r' || ch == '\n') {
                cout << "\n";
                break;
            } else if (ch == '\b') { // Retour arriere (Backspace)
                if (!ligne.empty()) {
                    ligne.pop_back();
                    cout << "\b \b" << flush;
                }
            } else if (ch >= 32 && ch <= 126) {
                ligne.push_back((char)ch);
                cout << (char)ch << flush;
            }
        }
        try {
            if (!ligne.empty()) {
                size_t pos;
                int val = stoi(ligne, &pos);
                if (pos == ligne.size()) return val;
            }
        } catch (...) {}
        cout << "Entree invalide. Veuillez saisir un nombre valide (ou F11 / Echap / Q).\n";
    }
#else
    // Version standard multiplateforme
    int valeur;
    while (true) {
        cout << message;
        if (cin >> valeur) {
            cin.ignore(10000, '\n');
            return valeur;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Entree invalide.\n";
    }
#endif
}

void Application::afficherMenu() {
    if (positionMenu == PositionMenu::HAUT) {
        afficherBarreNavigation();
        cout << "\n--- ZONE PRINCIPALE DE CONTENU ---\n";
    } else if (positionMenu == PositionMenu::GAUCHE || positionMenu == PositionMenu::DROITE) {
        afficherMenuVertical();
        cout << "\n--- ZONE PRINCIPALE DE CONTENU ---\n";
    }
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

void Application::sousMenuAudio(int idManga) {
    const Manga* m = biblio.trouverMangaParId(idManga);
    string cheminAudio = m ? m->getMedia().audio : "";
    int volPisteDefaut = m ? m->getMedia().audioVolume : 70;
    bool pisteActive = m ? m->getMedia().audioEnabled : true;

    int choixAudio;
    do {
        cout << "\n--- Controle Audio (Etape 8) ---\n";
        audio.afficherEtat();
        cout << "1. Lecture (Play)\n";
        cout << "2. Pause\n";
        cout << "3. Reprise (Resume)\n";
        cout << "4. Arret (Stop)\n";
        cout << "5. Regler le volume de la piste (0-100)\n";
        cout << "6. Regler le volume global (0-100)\n";
        cout << "7. Activer / Desactiver le son global\n";
        cout << "0. Retour\n";
        choixAudio = lireEntier("Votre choix : ");

        if (choixAudio == 1) {
            audio.jouer(cheminAudio, volPisteDefaut, pisteActive);
        } else if (choixAudio == 2) {
            audio.pause();
        } else if (choixAudio == 3) {
            audio.reprendre();
        } else if (choixAudio == 4) {
            audio.arreter();
        } else if (choixAudio == 5) {
            int vol = lireEntier("Nouveau volume de la piste (0-100) : ");
            audio.setVolumePiste(vol);
        } else if (choixAudio == 6) {
            int vol = lireEntier("Nouveau volume global (0-100) : ");
            audio.setVolumeGlobal(vol);
        } else if (choixAudio == 7) {
            audio.setActif(!audio.estActif());
        }
    } while (choixAudio != 0);
}

void Application::traiterChoix(int choix) {
    switch (choix) {
        case 1: biblio.afficheTous(); break;
        case 2: {
            int id = lireEntier("ID du nouveau manga : ");
            string titre, statut;
            cout << "Titre : ";
            getline(cin, titre);
            int chapitres = lireEntier("Nombre de chapitres (0 si inconnu) : ");
            double score;
            cout << "Score (0 a 10) : ";
            cin >> score;
            cin.ignore(10000, '\n');
            cout << "Statut (En cours / Termine) : ";
            getline(cin, statut);

            biblio.ajouterManga(Manga(id, titre, chapitres, score, "", {}, "Inconnu", "Inconnue", statut));
            biblio.sauvegarderJSONSecurise(fichierActuel);
            break;
        }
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
                cout << "3. Gerer et ecouter l'audio (Etape 8)\n";
                cout << "0. Retour au menu principal\n";
                actionMedia = lireEntier("Votre choix : ");

                if (actionMedia == 1) {
                    biblio.ouvrirCouverture(id);
                } else if (actionMedia == 2) {
                    biblio.ouvrirBandeAnnonce(id);
                } else if (actionMedia == 3) {
                    sousMenuAudio(id);
                }
            } while (actionMedia != 0);
            break;
        }
        
        case 6: {
            int id = lireEntier("ID du manga a modifier : ");
            string titre, statut;
            cout << "Nouveau titre (laisser vide pour conserver) : ";
            getline(cin, titre);
            int chapitres = lireEntier("Nouveaux chapitres (-1 pour conserver) : ");
            double score;
            cout << "Nouveau score (-1 pour conserver) : ";
            cin >> score;
            cin.ignore(10000, '\n');
            cout << "Nouveau statut (laisser vide pour conserver) : ";
            getline(cin, statut);

            if (biblio.modifierManga(id, titre, chapitres, score, statut)) {
                cout << "Manga modifie avec succes.\n";
                biblio.sauvegarderJSONSecurise(fichierActuel);
            } else {
                cout << "Aucun manga trouve avec cet ID.\n";
            }
            break;
        }
        case 7: {
            int id = lireEntier("ID du manga a supprimer : ");
            cout << "Confirmer la suppression definitive ? (o/n) : ";
            char rep;
            cin >> rep;
            cin.ignore(10000, '\n');
            if (biblio.supprimerMangaAvecConfirmation(id, rep == 'o' || rep == 'O')) {
                cout << "Manga supprime.\n";
                biblio.sauvegarderJSONSecurise(fichierActuel);
            }
            break;
        }
        case 8: {
            cout << "\n--- Gestion des Personnages (Etape 12) ---\n";
            cout << "1. Rechercher un personnage\n";
            cout << "2. Ajouter un personnage a un manga\n";
            cout << "3. Modifier un personnage\n";
            cout << "4. Supprimer un personnage\n";
            int sub = lireEntier("Votre choix : ");
            if (sub == 1) {
                string nomPerso;
                cout << "Nom du personnage : ";
                getline(cin, nomPerso);
                biblio.rechercherPersonnageGlobal(nomPerso);
            } else if (sub == 2) {
                int idM = lireEntier("ID du manga : ");
                int idP = lireEntier("ID du personnage : ");
                string nom, role, desc;
                cout << "Nom : "; getline(cin, nom);
                cout << "Role : "; getline(cin, role);
                cout << "Description : "; getline(cin, desc);
                int ageVal = lireEntier("Age (-1 si inconnu) : ");
                optional<int> ageOpt = (ageVal >= 0) ? optional<int>(ageVal) : nullopt;

                if (biblio.ajouterPersonnageAuManga(idM, Personnage(idP, nom, ageOpt, nullopt, role, desc, {}, ""))) {
                    cout << "Personnage ajoute.\n";
                    biblio.sauvegarderJSONSecurise(fichierActuel);
                }
            } else if (sub == 3) {
                int idM = lireEntier("ID du manga : ");
                int idP = lireEntier("ID du personnage : ");
                string role;
                cout << "Nouveau role : "; getline(cin, role);
                int ageVal = lireEntier("Nouvel age (-1 si inconnu) : ");
                optional<int> ageOpt = (ageVal >= 0) ? optional<int>(ageVal) : nullopt;
                if (biblio.modifierPersonnageDuManga(idM, idP, role, ageOpt)) {
                    cout << "Personnage modifie.\n";
                    biblio.sauvegarderJSONSecurise(fichierActuel);
                } else {
                    cout << "Manga ou personnage introuvable.\n";
                }
            } else if (sub == 4) {
                int idM = lireEntier("ID du manga : ");
                int idP = lireEntier("ID du personnage a supprimer : ");
                if (biblio.supprimerPersonnageDuManga(idM, idP)) {
                    cout << "Personnage supprime.\n";
                    biblio.sauvegarderJSONSecurise(fichierActuel);
                } else {
                    cout << "Manga ou personnage introuvable.\n";
                }
            }
            break;
        }
        case 9: sousMenuParametres(); break;
        case 10: {
            basculerPleinEcranConsole();
            break;
        }
        case 0: cout << "Au revoir !\n"; break;
        default: cout << "Choix hors plage. Veuillez reessayer.\n";
    }
}
void Application::basculerPleinEcranConsole() {
#ifdef _WIN32
    // Simule le raccourci natif Alt+Entree du terminal Windows pour basculer fenetre / plein ecran
    keybd_event(VK_MENU, 0x38, 0, 0);
    keybd_event(VK_RETURN, 0x1c, 0, 0);
    keybd_event(VK_RETURN, 0x1c, KEYEVENTF_KEYUP, 0);
    keybd_event(VK_MENU, 0x38, KEYEVENTF_KEYUP, 0);
    modePleinEcran = !modePleinEcran;
    cout << "[Affichage] Basculement en mode "
         << (modePleinEcran ? "PLEIN ECRAN" : "FENETRE") << ".\n";
#else
    cout << "[Limites Console] Le plein ecran est gere par le terminal systeme.\n";
#endif
}

void Application::executer() {
    chargerConfig();
    biblio.chargerJSON(fichierActuel);
    int choix;
    do {
        effacerEcran();
        if (positionMenu != PositionMenu::BAS) {
            afficherMenu();
        } else {
            cout << "--- ZONE PRINCIPALE DE CONTENU ---\n";
        }

        cout << "(Pret - Saisissez une option pour afficher le contenu ici)\n";
        if (positionMenu == PositionMenu::BAS) {
            cout << "\n";
            afficherBarreNavigation();
        }

        choix = lireEntier("Votre choix : ");
        effacerEcran();
        if (positionMenu != PositionMenu::BAS) {
            afficherMenu();
        }
        traiterChoix(choix);

        if (positionMenu == PositionMenu::BAS && choix != 0) {
            cout << "\n";
            afficherBarreNavigation();
        }
        if (choix != 0) {
            cout << "\nAppuyez sur Entree pour revenir a l'accueil...";
            cin.get();
        }
    } while (choix != 0);
}

void Application::effacerEcran() {
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[1;1H";
#endif
}

void Application::chargerConfig() {
    ifstream f("config.json");
    if (!f.is_open()) return;
    try {
        json j;
        f >> j;
        if (j.contains("position_menu") && j["position_menu"].is_string()) {
            string pos = j["position_menu"].get<string>();
            if (pos == "HAUT") positionMenu = PositionMenu::HAUT;
            else if (pos == "BAS") positionMenu = PositionMenu::BAS;
            else if (pos == "GAUCHE") positionMenu = PositionMenu::GAUCHE;
            else if (pos == "DROITE") positionMenu = PositionMenu::DROITE;
        }
    } catch (...) {}
}

void Application::sauvegarderConfig() const {
    ofstream f("config.json");
    if (!f.is_open()) return;
    string pos = "HAUT";
    if (positionMenu == PositionMenu::BAS) pos = "BAS";
    else if (positionMenu == PositionMenu::GAUCHE) pos = "GAUCHE";
    else if (positionMenu == PositionMenu::DROITE) pos = "DROITE";

    json j = {{"position_menu", pos}};
    f << j.dump(4);
}

void Application::changerDispositionMenu() {
    cout << "\n--- Choisir la disposition du menu (Etape 11) ---\n";
    cout << "1. Menu Horizontal en HAUT\n";
    cout << "2. Menu Horizontal en BAS\n";
    cout << "3. Menu Vertical a GAUCHE\n";
    cout << "4. Menu Vertical a DROITE\n";
    int c = lireEntier("Votre choix : ");
    if (c == 1) positionMenu = PositionMenu::HAUT;
    else if (c == 2) positionMenu = PositionMenu::BAS;
    else if (c == 3) positionMenu = PositionMenu::GAUCHE;
    else if (c == 4) positionMenu = PositionMenu::DROITE;
    else {
        cout << "Choix invalide.\n";
        return;
    }
    sauvegarderConfig();
    cout << "[Config] Disposition memorisee dans config.json !\n";
}

void Application::afficherBarreNavigation() const {
    cout << "=====================================================================================\n";
    cout << " MENU : [1] CATALOGUE | [2] AJOUT | [3] RECHERCHE | [4] TRI | [5] DETAILS | [6] MODIF\n";
    cout << "        [7] SUPPR     | [8] PERSO | [9] PARAM     | [10] PLEIN ECRAN | [11] DISPOSITION | [0] QUITTER\n";
    cout << "=====================================================================================\n";
}

void Application::afficherMenuVertical() const {
    string alignement = (positionMenu == PositionMenu::DROITE) ? "\t\t\t\t\t" : "";
    cout << alignement << "+----------------------------+\n";
    cout << alignement << "|      MANGA MANAGER         |\n";
    cout << alignement << "+----------------------------+\n";
    cout << alignement << "| 1. Catalogue complet       |\n";
    cout << alignement << "| 2. Ajouter un manga        |\n";
    cout << alignement << "| 3. Rechercher un manga     |\n";
    cout << alignement << "| 4. Trier les mangas        |\n";
    cout << alignement << "| 5. Details & Multimedia    |\n";
    cout << alignement << "| 6. Modifier un manga       |\n";
    cout << alignement << "| 7. Supprimer un manga      |\n";
    cout << alignement << "| 8. Rechercher personnage   |\n";
    cout << alignement << "| 9. Parametres JSON         |\n";
    cout << alignement << "| 10. Plein ecran (F11)      |\n";
    cout << alignement << "| 11. Disposition menu       |\n";
    cout << alignement << "| 0. Quitter (ou touche Q)   |\n";
    cout << alignement << "+----------------------------+\n";
}