#include "Manga.h"
#include <iostream>

using namespace std;

Manga::Manga()
    : id(0), titre(""), titreOriginal(""), chapitres(0), score(0.0),
      auteur("Inconnu"), datePublication("Inconnue"), statut("Inconnu"),
      synopsis("Aucun synopsis disponible.") {}

Manga::Manga(int id, string titre, int chapitres, double score,
             string titreOriginal, vector<string> titresAlternatifs,
             string auteur, string datePublication, string statut,
             string synopsis, vector<string> genres,
             Media media, vector<Personnage> personnages)
    : id(id), titre(titre), titreOriginal(titreOriginal),
      titresAlternatifs(titresAlternatifs), chapitres(chapitres), score(score),
      auteur(auteur), datePublication(datePublication), statut(statut),
      synopsis(synopsis), genres(genres), media(media), personnages(personnages) {}

int Manga::getId() const { return id; }
string Manga::getTitre() const { return titre; }
int Manga::getChapitres() const { return chapitres; }
double Manga::getScore() const { return score; }
string Manga::getStatut() const { return statut; }
vector<string> Manga::getGenres() const { return genres; }
Media Manga::getMedia() const { return media; }
const vector<Personnage>& Manga::getPersonnages() const { return personnages; }

void Manga::afficherInformations() const {
    cout << "ID: " << id
         << " | TITRE: " << titre
         << " | CHAPITRES: " << (chapitres == 0 ? "Inconnu" : to_string(chapitres))
         << " | SCORE: " << score
         << " | STATUT: " << statut << endl;
}

void Manga::afficherFicheComplete() const {
    cout << "\n================ FICHE DETAILLEE ================\n";
    cout << "ID                : " << id << "\n";
    cout << "Titre             : " << titre << "\n";
    if (!titreOriginal.empty()) {
        cout << "Titre original    : " << titreOriginal << "\n";
    }
    if (!titresAlternatifs.empty()) {
        cout << "Titres alternatifs: ";
        for (size_t i = 0; i < titresAlternatifs.size(); i++) {
            cout << titresAlternatifs[i] << (i + 1 < titresAlternatifs.size() ? ", " : "");
        }
        cout << "\n";
    }
    cout << "Auteur            : " << auteur << "\n";
    cout << "Date publication  : " << datePublication << "\n";
    cout << "Statut            : " << statut << "\n";
    cout << "Chapitres         : " << (chapitres == 0 ? "Inconnu" : to_string(chapitres)) << "\n";
    cout << "Score             : " << score << "\n";

    cout << "Genres            : ";
    if (genres.empty()) {
        cout << "Non renseignes\n";
    } else {
        for (size_t i = 0; i < genres.size(); i++) {
            cout << genres[i] << (i + 1 < genres.size() ? ", " : "");
        }
        cout << "\n";
    }

    cout << "Synopsis          : " << synopsis << "\n";
    cout << "--- Medias ---\n";
    cout << "  Couverture      : " << (media.cover.empty() ? "Aucune" : media.cover) << "\n";
    cout << "  Bande-annonce   : " << (media.trailer.empty() ? "Aucune" : media.trailer) << "\n";
    cout << "  Audio           : " << (media.audio.empty() ? "Aucun" : media.audio) << "\n";

    cout << "--- Personnages ---\n";
    if (personnages.empty()) {
        cout << "  Aucun personnage enregistre.\n";
    } else {
        for (const auto& p : personnages) {
            p.afficherFiche();
        }
    }
    cout << "=================================================\n";
}