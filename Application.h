#ifndef APPLICATION_H
#define APPLICATION_H

#include "Bibliotheque.h"
#include <string>

class Application {
private:
    Bibliotheque biblio;
    std::string fichierActuel = "mangas.json";

    int lireEntier(const std::string& message);
    void afficherMenu() const;
    void traiterChoix(int choix);

    void sousMenuRecherche();
    void sousMenuTri();
    void sousMenuGestion();
    void sousMenuParametres();

public:
    void executer();
};

#endif
