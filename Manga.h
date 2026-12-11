#ifndef MANGA_H
#define MANGA_H

#include <string>
#include <vector>
#include "Personnage.h"

struct Media {
    std::string cover = "";
    std::string trailer = "";
    std::string audio = "";
    bool audioEnabled = true;
    int audioVolume = 70;
};

class Manga {
private:
    int id;
    std::string titre;
    std::string titreOriginal;
    std::vector<std::string> titresAlternatifs;
    int chapitres;
    double score;
    std::string auteur;
    std::string datePublication;
    std::string statut;
    std::string synopsis;
    std::vector<std::string> genres;
    Media media;
    std::vector<Personnage> personnages;

public:
    Manga();
    Manga(int id, std::string titre, int chapitres, double score,
          std::string titreOriginal = "",
          std::vector<std::string> titresAlternatifs = {},
          std::string auteur = "Inconnu",
          std::string datePublication = "Inconnue",
          std::string statut = "Inconnu",
          std::string synopsis = "Aucun synopsis disponible.",
          std::vector<std::string> genres = {},
          Media media = Media(),
          std::vector<Personnage> personnages = {});

    int getId() const;
    std::string getTitre() const;
    int getChapitres() const;
    double getScore() const;
    std::string getStatut() const;
    std::vector<std::string> getGenres() const;
    Media getMedia() const;
    const std::vector<Personnage>& getPersonnages() const;

    void afficherInformations() const;
    void setTitre(const std::string& t);
    void setChapitres(int c);
    void setScore(double s);
    void setStatut(const std::string& st);
    void ajouterPersonnage(const Personnage& p);
    bool modifierPersonnage(int idPerso, const std::string& nouveauRole, std::optional<int> nouvelAge);
    bool supprimerPersonnage(int idPerso);
    void afficherFicheComplete() const;
};

#endif