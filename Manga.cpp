#include "Manga.h"
#include <iomanip>
#include <iostream>
using namespace std;
Manga::Manga(){
    id=0;
    titre="inconnue";
    chapitres=-1;
    score=0;
}
Manga::Manga(int id, string titre, int chapitres, double score){
    this->id=id;
    this->titre=titre;
    this->chapitres=chapitres;
    this->score=score; 
}
int Manga::getId() const{
    return id;
}
string Manga::getTitre() const{
    return titre;
}
int Manga::getChapitres() const{
    return chapitres;
}
double Manga::getScore() const{
    return score;
} 
void Manga::afficherInformations() const {
    cout << "ID: " << id
         << " | TITRE: " << titre
         << " | CHAPITRES: " << chapitres
         << " | SCORE: " << score << endl;
}

void Manga::afficher() const{
    string titreAffiche= titre;
    if(titreAffiche.size()>35){
        titreAffiche= titreAffiche.substr(0,32)+"...";

    }
    cout<< left
        <<setw(8)<<id
        <<setw(38)<<titreAffiche
        <<setw(10)<<(chapitres<0 
            ?
        string("?")
        : 
        to_string(chapitres))
            << fixed<< setprecision(2)
            <<score<<endl;

             

}