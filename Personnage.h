#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <string>
#include <vector>
#include <optional>

class Personnage {
private:
    int id;
    std::string nom;
    std::optional<int> age;       // Facultatif (null -> std::nullopt)
    std::optional<double> taille; // Facultatif en cm (null -> std::nullopt)
    std::string role;
    std::string description;
    std::vector<std::string> capacites;
    std::string image;

public:
    Personnage();
    Personnage(int id, std::string nom, std::optional<int> age,
               std::optional<double> taille, std::string role,
               std::string description, std::vector<std::string> capacites,
               std::string image);

    int getId() const;
    std::string getNom() const;
    std::optional<int> getAge() const;
    std::optional<double> getTaille() const;
    std::string getRole() const;
    std::string getDescription() const;
    std::vector<std::string> getCapacites() const;
    std::string getImage() const;

    void afficherResume() const;
    void afficherFiche() const;
};

#endif