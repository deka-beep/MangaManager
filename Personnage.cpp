#include "Personnage.h"
#include <iostream>

using namespace std;

Personnage::Personnage()
    : id(0), nom("Inconnu"), age(nullopt), taille(nullopt),
      role("Non renseigne"), description("Aucune description disponible."), image("") {}

Personnage::Personnage(int id, string nom, optional<int> age,
                       optional<double> taille, string role,
                       string description, vector<string> capacites, string image)
    : id(id), nom(nom), age(age), taille(taille), role(role),
      description(description), capacites(capacites), image(image) {}

int Personnage::getId() const { return id; }
string Personnage::getNom() const { return nom; }
optional<int> Personnage::getAge() const { return age; }
optional<double> Personnage::getTaille() const { return taille; }
string Personnage::getRole() const { return role; }
string Personnage::getDescription() const { return description; }
vector<string> Personnage::getCapacites() const { return capacites; }
string Personnage::getImage() const { return image; }

void Personnage::afficherResume() const {
    cout << "  [" << id << "] " << nom << " (" << role << ") - Age : "
         << (age.has_value() ? to_string(age.value()) + " ans" : "Inconnu") << "\n";
}

void Personnage::afficherFiche() const {
    cout << "\n  --- Fiche Personnage : " << nom << " (ID: " << id << ") ---\n";
    cout << "  Role        : " << role << "\n";
    cout << "  Age         : " << (age.has_value() ? to_string(age.value()) + " ans" : "Inconnu") << "\n";
    cout << "  Taille      : " << (taille.has_value() ? to_string((int)taille.value()) + " cm" : "Inconnue") << "\n";
    cout << "  Description : " << description << "\n";
    cout << "  Capacites   : ";
    if (capacites.empty()) {
        cout << "Aucune renseignee\n";
    } else {
        for (size_t i = 0; i < capacites.size(); i++) {
            cout << capacites[i] << (i + 1 < capacites.size() ? ", " : "");
        }
        cout << "\n";
    }
    cout << "  Portrait    : " << (image.empty() ? "Aucun" : image) << "\n";
}