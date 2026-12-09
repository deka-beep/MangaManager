#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include "AudioService.h"
#include <string>


class Application {
private:
    
    Bibliotheque biblio;
    AudioService audio;
    void sousMenuAudio(int idManga);
    std::string fichierActuel = "mangas.json";

    int lireEntier(const std::string& message);
    void afficherMenu() const;
    void traiterChoix(int choix);

    void sousMenuRecherche();
    void sousMenuTri();
    void sousMenuGestion();
    void sousMenuParametres();
    bool modePleinEcran = false;
    void basculerPleinEcranConsole();

public:
    void executer();
};

#endif
