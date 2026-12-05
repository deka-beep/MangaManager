#ifndef MANGA_H
#define MANGA_H

#include <iostream>
#include <string>
using namespace std;

class Manga {
    private:
        int id;
        string titre;
        int chapitres;
        double score;
    public :
        Manga();
        Manga(int id, string titre, int chapitres, double score);
        int getId() const;
        string getTitre() const;
        int getChapitres() const;
        double getScore() const;
        void afficherInformations() const;

        void afficher() const;

            
};
#endif