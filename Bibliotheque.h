
#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H
#include <iostream>
#include "Manga.h"
#include <string>
#include <vector>
using namespace std;

class Bibliotheque{
    private:
        vector<Manga> liste;
    public:
    
    void trieParTitre();
    void chargerJSON(string nomFichier);
    void trieParID();
    void trieParChapitre();
    void ajouterManga(const Manga& m);
    void rechercherParTitre(const string& motCle) const;
    void trieParScore();
    void afficheTous();
    bool supprimerManga(int id);
    bool modifierManga(int id, const string& nouveauTitre, int nouveauxChapitres, double nouveauxScore);
    void afficherTop5();
    void consulterDetails(int id) const;
    void filtrerParScoreMin(double scoreMin) const;
    void ouvrirCouverture(int id) const;
    void ouvrirBandeAnnonce(int id) const;
    const Manga* trouverMangaParId(int id) const;
    void rechercherPersonnageGlobal(const std::string& motCle) const;
    bool sauvegarderJSONSecurise(const std::string& nomFichier) const;
    bool modifierManga(int id, const std::string& nouveauTitre, int nouveauxChapitres, double nouveauScore, const std::string& nouveauStatut);
    bool supprimerMangaAvecConfirmation(int id, bool confirme);
    bool ajouterPersonnageAuManga(int idManga, const Personnage& p);
    bool modifierPersonnageDuManga(int idManga, int idPerso, const std::string& nouveauRole, std::optional<int> nouvelAge);
    bool supprimerPersonnageDuManga(int idManga, int idPerso);
    const std::vector<Manga>& getListe() const { return liste; }


};
#endif