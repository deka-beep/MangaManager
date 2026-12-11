#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include "AudioService.h"
#include <string>

enum class PositionMenu {
    HAUT,
    BAS,
    GAUCHE,
    DROITE
};

class Application {
private:
    Bibliotheque biblio;
    AudioService audio;
    std::string fichierActuel = "mangas.json";
    bool modePleinEcran = false;
    PositionMenu positionMenu = PositionMenu::HAUT;
    void sousMenuRecherche();

    void effacerEcran();
    void chargerConfig();
    void sauvegarderConfig() const;
    void basculerPleinEcranConsole();
    void changerDispositionMenu();
    void afficherBarreNavigation() const;
    void afficherMenuVertical() const;

    void afficherMenu();
    int lireEntier(const std::string& message);
    void sousMenuTri();
    void sousMenuGestion();
    void sousMenuParametres();
    void sousMenuAudio(int idManga);
    void traiterChoix(int choix);

public:
    void executer();
};

#endif