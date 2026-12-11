// ============================================================================
// ARCHIVE ETAPE 1 : Code initial procedural commente (avant passage en POO)
// Objectif : Conserver une copie commentee du parseur manuel (ifstream,
//            stringstream, valeur(), stoi/stod) et du tri corrige.
// ============================================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>   // Pour std::isspace
#include <utility>  // Pour std::swap

using namespace std;

// Structure procedurale regroupant les donnees d'un manga
struct Manga {
    int id;
    string titre;
    int chapitres;
    double score;
};

// Fonction d'extraction manuelle d'une valeur associee a une cle dans une chaine JSON
string valeur(const string& texte, const string& cle) {
    size_t pos = texte.find("\"" + cle + "\"");
    if (pos == string::npos) return "";
    pos = texte.find(":", pos);
    if (pos == string::npos) return "";
    pos++;
    while (pos < texte.size() && isspace(static_cast<unsigned char>(texte[pos]))) pos++;
    if (pos < texte.size() && texte[pos] == '"') {
        size_t fin = texte.find('"', pos + 1);
        return (fin != string::npos) ? texte.substr(pos + 1, fin - pos - 1) : "";
    }
    size_t fin = texte.find_first_of(",}", pos);
    return (fin != string::npos) ? texte.substr(pos, fin - pos) : "";
}

// Charge les mangas depuis mangas.json via ifstream et stringstream
vector<Manga> chargerInitial(const string& fichierNom) {
    vector<Manga> liste;
    ifstream fichier(fichierNom);
    if (!fichier.is_open()) return liste;

    stringstream buffer;
    buffer << fichier.rdbuf(); // Lecture complete du flux en memoire
    string contenu = buffer.str();

    size_t pos = 0;
    while ((pos = contenu.find("\"mal_id\"", pos)) != string::npos) {
        size_t debutObj = contenu.rfind('{', pos);
        size_t finObj = contenu.find('}', pos);
        if (debutObj == string::npos || finObj == string::npos) break;

        string bloc = contenu.substr(debutObj, finObj - debutObj + 1);
        Manga m;
        // Conversions securisees chaine -> entier/flottant (stoi / stod)
        try { m.id = stoi(valeur(bloc, "mal_id")); } catch (...) { m.id = 0; }
        m.titre = valeur(bloc, "title");
        string ch = valeur(bloc, "chapters");
        try { m.chapitres = (ch == "null" || ch.empty()) ? 0 : stoi(ch); } catch (...) { m.chapitres = 0; }
        try { m.score = stod(valeur(bloc, "score")); } catch (...) { m.score = 0.0; }

        liste.push_back(m);
        pos = finObj + 1;
    }
    return liste;
}

// Tri a bulles corrige (boucle interne j < liste.size() - 1 - i)
void trierParId(vector<Manga>& liste) {
    for (size_t i = 0; i < liste.size(); i++) {
        for (size_t j = 0; j + 1 < liste.size() - i; j++) {
            if (liste[j].id > liste[j + 1].id) {
                swap(liste[j], liste[j + 1]);
            }
        }
    }
}

int main() {
    vector<Manga> liste = chargerInitial("mangas.json");
    trierParId(liste);
    for (const auto& m : liste) {
        cout << m.id << " - " << m.titre << " (" << m.score << "/10)\n";
    }
    return 0;
}
