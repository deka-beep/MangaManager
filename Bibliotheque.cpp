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
#include <filesystem>
#include <cstdlib>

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

            string titreOriginal = "";
            if (item.contains("title_japanese") && item["title_japanese"].is_string()) {
                titreOriginal = item["title_japanese"].get<string>();
            } else if (item.contains("original_title") && item["original_title"].is_string()) {
                titreOriginal = item["original_title"].get<string>();
            }

            vector<string> titresAlt;
            if (item.contains("alternative_titles") && item["alternative_titles"].is_array()) {
                for (const auto& t : item["alternative_titles"]) {
                    if (t.is_string()) titresAlt.push_back(t.get<string>());
                }
            }

            string auteur = "Inconnu";
            if (item.contains("author") && item["author"].is_string() && !item["author"].get<string>().empty()) {
                auteur = item["author"].get<string>();
            }

            string datePub = "Inconnue";
            if (item.contains("date") && item["date"].is_string() && !item["date"].get<string>().empty()) {
                datePub = item["date"].get<string>();
            }

            string statut = "Inconnu";
            if (item.contains("status") && item["status"].is_string() && !item["status"].get<string>().empty()) {
                statut = item["status"].get<string>();
            }

            string synopsis = "Aucun synopsis disponible.";
            if (item.contains("synopsis") && item["synopsis"].is_string() && !item["synopsis"].get<string>().empty()) {
                synopsis = item["synopsis"].get<string>();
            }

            vector<string> genres;
            if (item.contains("genres") && item["genres"].is_array()) {
                for (const auto& g : item["genres"]) {
                    if (g.is_string()) genres.push_back(g.get<string>());
                    else if (g.is_object() && g.contains("name") && g["name"].is_string()) {
                        genres.push_back(g["name"].get<string>());
                    }
                }
            }

            // Objet imbrique "media"
            Media media;
            if (item.contains("media") && item["media"].is_object()) {
                const auto& mObj = item["media"];
                if (mObj.contains("cover") && mObj["cover"].is_string()) media.cover = mObj["cover"].get<string>();
                if (mObj.contains("trailer") && mObj["trailer"].is_string()) media.trailer = mObj["trailer"].get<string>();
                if (mObj.contains("audio")) {
                    if (mObj["audio"].is_string()) {
                        media.audio = mObj["audio"].get<string>();
                    } else if (mObj["audio"].is_object()) {
                        const auto& aObj = mObj["audio"];
                        if (aObj.contains("file") && aObj["file"].is_string())
                            media.audio = aObj["file"].get<string>();
                        if (aObj.contains("enabled") && aObj["enabled"].is_boolean())
                            media.audioEnabled = aObj["enabled"].get<bool>();
                        if (aObj.contains("volume") && aObj["volume"].is_number_integer())
                            media.audioVolume = max(0, min(100, aObj["volume"].get<int>()));
                    }
                }
            }

            // Tableau d'objets "characters"
            vector<Personnage> persos;
         if (item.contains("characters") && item["characters"].is_array()) {
             int autoId = 1;
             for (const auto& c : item["characters"]) {
                 if (c.is_object()) {
                     int cId = (c.contains("id") && c["id"].is_number_integer()) ? c["id"].get<int>() : autoId;
                     string cNom = (c.contains("name") && c["name"].is_string()) ? c["name"].get<string>() : "Inconnu";

                     optional<int> cAge = nullopt;
                     if (c.contains("age") && c["age"].is_number_integer()) {
                         cAge = c["age"].get<int>();
                     }

                     optional<double> cTaille = nullopt;
                     if (c.contains("height") && c["height"].is_number()) {
                         cTaille = c["height"].get<double>();
                     }

                     string cRole = (c.contains("role") && c["role"].is_string()) ? c["role"].get<string>() : "Non renseigne";
                     string cDesc = (c.contains("description") && c["description"].is_string()) ? c["description"].get<string>() : "Aucune description disponible.";

                     vector<string> cCap;
                     if (c.contains("abilities") && c["abilities"].is_array()) {
                         for (const auto& ab : c["abilities"]) {
                             if (ab.is_string()) cCap.push_back(ab.get<string>());
                         }
                     }

                     string cImg = (c.contains("image") && c["image"].is_string()) ? c["image"].get<string>() : "";
                     persos.push_back(Personnage(cId, cNom, cAge, cTaille, cRole, cDesc, cCap, cImg));
                     autoId++;
                 }
             }
         }

            liste.push_back(Manga(id, titre, chapitres, score, titreOriginal, titresAlt,
                                  auteur, datePub, statut, synopsis, genres, media, persos));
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
        
        it->afficherFicheComplete();   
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

// --- 5. Gestion Multimedia : Images et Videos (Etape 7) ---
static void ouvrirFichierMediaSecurise(const string& cheminRelatif, const string& typeMedia) {
    if (cheminRelatif.empty()) {
        cout << "[Repli] Aucun chemin " << typeMedia << " renseigne pour ce manga.\n";
        return;
    }

    namespace fs = std::filesystem;
    if (!fs::exists(cheminRelatif) || !fs::is_regular_file(cheminRelatif)) {
        cout << "[Repli] Fichier " << typeMedia << " introuvable : " << cheminRelatif << "\n";
        return;
    }

    // Securite : refuser tout caractere de commande shell dans le chemin JSON
    const string interdits = "&|;`$><\"";
    if (cheminRelatif.find_first_of(interdits) != string::npos) {
        cout << "[Securite] Chemin media invalide refuse.\n";
        return;
    }

    cout << "Ouverture de " << typeMedia << " (" << cheminRelatif << ") dans le lecteur externe...\n";

#ifdef _WIN32
    string commande = "start \"\" \"" + cheminRelatif + "\"";
    system(commande.c_str());
#elif __APPLE__
    string commande = "open \"" + cheminRelatif + "\"";
    system(commande.c_str());
#else
    string commande = "xdg-open \"" + cheminRelatif + "\"";
    system(commande.c_str());
#endif
}

void Bibliotheque::ouvrirCouverture(int id) const {
    auto it = find_if(liste.begin(), liste.end(), [id](const Manga& m) {
        return m.getId() == id;
    });
    if (it == liste.end()) {
        cout << "Aucun manga trouve avec l'ID " << id << ".\n";
        return;
    }
    ouvrirFichierMediaSecurise(it->getMedia().cover, "la couverture");
}

void Bibliotheque::ouvrirBandeAnnonce(int id) const {
    auto it = find_if(liste.begin(), liste.end(), [id](const Manga& m) {
        return m.getId() == id;
    });
    if (it == liste.end()) {
        cout << "Aucun manga trouve avec l'ID " << id << ".\n";
        return;
    }
    ouvrirFichierMediaSecurise(it->getMedia().trailer, "la bande-annonce");
}
const Manga* Bibliotheque::trouverMangaParId(int id) const {
    auto it = find_if(liste.begin(), liste.end(), [id](const Manga& m) {
        return m.getId() == id;
    });
    if (it != liste.end()) {
        return &(*it);
    }
    return nullptr;
}
void Bibliotheque::rechercherPersonnageGlobal(const string& motCle) const {
    string recherche = motCle;
    transform(recherche.begin(), recherche.end(), recherche.begin(), ::tolower);

    bool trouve = false;
    cout << "\n--- Recherche de personnage : \"" << motCle << "\" ---\n";
    for (const auto& m : liste) {
        for (const auto& p : m.getPersonnages()) {
            string nomMin = p.getNom();
            transform(nomMin.begin(), nomMin.end(), nomMin.begin(), ::tolower);
            if (nomMin.find(recherche) != string::npos) {
                cout << "Manga : " << m.getTitre() << " (ID Manga: " << m.getId() << ")";
                p.afficherFiche();
                trouve = true;
            }
        }
    }
    if (!trouve) {
        cout << "Aucun personnage correspondant trouve dans la bibliotheque.\n";
    }
}

// --- 6. CRUD Complet et Sauvegarde JSON Securisee (Etape 12) ---
bool Bibliotheque::sauvegarderJSONSecurise(const string& nomFichier) const {
    namespace fs = std::filesystem;
    string fichierTemp = nomFichier + ".tmp";

    try {
        json j = json::array();
        for (const auto& m : liste) {
            json jPersos = json::array();
            for (const auto& p : m.getPersonnages()) {
                json jp = {
                    {"id", p.getId()},
                    {"name", p.getNom()},
                    {"role", p.getRole()},
                    {"description", p.getDescription()},
                    {"abilities", p.getCapacites()},
                    {"image", p.getImage()}
                };
                jp["age"] = p.getAge().has_value() ? json(p.getAge().value()) : json(nullptr);
                jp["height"] = p.getTaille().has_value() ? json(p.getTaille().value()) : json(nullptr);
                jPersos.push_back(jp);
            }

            json jm = {
                {"mal_id", m.getId()},
                {"title", m.getTitre()},
                {"chapters", m.getChapitres() == 0 ? json(nullptr) : json(m.getChapitres())},
                {"score", m.getScore()},
                {"status", m.getStatut()},
                {"genres", m.getGenres()},
                {"media", {
                    {"cover", m.getMedia().cover},
                    {"trailer", m.getMedia().trailer},
                    {"audio", {
                        {"file", m.getMedia().audio},
                        {"enabled", m.getMedia().audioEnabled},
                        {"volume", m.getMedia().audioVolume}
                    }}
                }},
                {"characters", jPersos}
            };
            j.push_back(jm);
        }

        // 1. Ecriture dans le fichier temporaire
        ofstream out(fichierTemp);
        if (!out.is_open()) {
            cout << "[Erreur] Impossible d'ouvrir le fichier temporaire (permission refusee ?).\n";
            return false;
        }
        out << j.dump(4);
        out.flush();
        if (!out.good()) {
            cout << "[Erreur] Echec d'ecriture disque (disque plein ?). Sauvegarde precedente preservee.\n";
            out.close();
            fs::remove(fichierTemp);
            return false;
        }
        out.close();

        // 2. Verification de validite du fichier temporaire avant remplacement
        ifstream verif(fichierTemp);
        json jTest;
        verif >> jTest;
        verif.close();

        // 3. Remplacement atomique du fichier cible
        if (fs::exists(nomFichier)) {
            fs::remove(nomFichier);
        }
        fs::rename(fichierTemp, nomFichier);
        cout << "[Sauvegarde] Donnees enregistrees avec succes dans " << nomFichier << ".\n";
        return true;

    } catch (const exception& e) {
        cout << "[Erreur critique sauvegarde] " << e.what() << " -> Ancienne sauvegarde intacte.\n";
        if (fs::exists(fichierTemp)) fs::remove(fichierTemp);
        return false;
    }
}

bool Bibliotheque::modifierManga(int id, const string& nouveauTitre, int nouveauxChapitres, double nouveauScore, const string& nouveauStatut) {
    for (auto& m : liste) {
        if (m.getId() == id) {
            if (!nouveauTitre.empty()) m.setTitre(nouveauTitre);
            if (nouveauxChapitres >= 0) m.setChapitres(nouveauxChapitres);
            if (nouveauScore >= 0.0 && nouveauScore <= 10.0) m.setScore(nouveauScore);
            if (!nouveauStatut.empty()) m.setStatut(nouveauStatut);
            return true;
        }
    }
    return false;
}

bool Bibliotheque::supprimerMangaAvecConfirmation(int id, bool confirme) {
    if (!confirme) {
        cout << "[Annule] Suppression annulee par l'utilisateur.\n";
        return false;
    }
    auto it = remove_if(liste.begin(), liste.end(), [id](const Manga& m) {
        return m.getId() == id;
    });
    if (it != liste.end()) {
        liste.erase(it, liste.end());
        return true;
    }
    return false;
}

bool Bibliotheque::ajouterPersonnageAuManga(int idManga, const Personnage& p) {
    for (auto& m : liste) {
        if (m.getId() == idManga) {
            for (const auto& existant : m.getPersonnages()) {
                if (existant.getId() == p.getId()) {
                    cout << "[Erreur] Un personnage avec l'ID " << p.getId() << " existe deja dans ce manga.\n";
                    return false;
                }
            }
            m.ajouterPersonnage(p);
            return true;
        }
    }
    return false;
}

bool Bibliotheque::modifierPersonnageDuManga(int idManga, int idPerso, const string& nouveauRole, optional<int> nouvelAge) {
    for (auto& m : liste) {
        if (m.getId() == idManga) {
            return m.modifierPersonnage(idPerso, nouveauRole, nouvelAge);
        }
    }
    return false;
}

bool Bibliotheque::supprimerPersonnageDuManga(int idManga, int idPerso) {
    for (auto& m : liste) {
        if (m.getId() == idManga) {
            return m.supprimerPersonnage(idPerso);
        }
    }
    return false;
}