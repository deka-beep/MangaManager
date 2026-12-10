#include <iostream>
#include "Manga.h"
#include "Bibliotheque.h"

using namespace std;

int main() {
    Bibliotheque biblio;
    biblio.chargerJSON("mangas.json");

    int choix;
    do {
        cout << "\n------ Menu d'affichage ------\n";
        cout << "1- Trier par ID\n";
        cout << "2- Trier par chapitre\n";
        cout << "3- Trier par score\n";
        cout << "4- Afficher tous\n";
        cout << "0- Quitter\n";
        cout << "Votre choix : ";
        cin >> choix;

        switch (choix) {
            case 1:
                biblio.trieParID();
                biblio.afficheTous();
                break; 
            case 2:
                biblio.trieParChapitre();
                biblio.afficheTous();
                break;
            case 3:
                biblio.trieParScore();
                biblio.afficheTous();
                break;
            case 4:
                biblio.afficheTous();
                break;
            case 0:
                cout << "Au revoir !\n";
                break;
            default:
                cout << "Choix invalide.\n";
        }
    } while (choix != 0);

    return 0;
}
