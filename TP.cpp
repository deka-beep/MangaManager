/**
 * 
 *  Travail à faire :
 *    1- affichage par ID
 *    2- affichage par Chap
 *    3- affichage par Score
 *    4- Créer un ménu d'affichage pour les 3 premiers cas
 *    5- Passer d'un programme procédurale à un programme OOP
 * 
 * 
 * */

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;
struct Manga {
	int id;
	string titre;
	int chapitres;
	double score;
};

// Extraction d'une valeur JSON simple
string valeur(const string& obj, const string& cle) {
	string motif = "\"" + cle + "\":";
	size_t p = obj.find(motif);

	if (p == string::npos)
		return "";

	p += motif.size();

	while (p < obj.size() && isspace(
	            static_cast<unsigned char>(obj[p]))) {
		p++;
	}

	if (p >= obj.size())
		return "";

	// Chaîne de caractères
	if (obj[p] == '"') {
		size_t fin = obj.find('"', p + 1);

		if (fin == string::npos)
			return "";

		return obj.substr(p + 1, fin - p - 1);
	}

	// Nombre ou null
	size_t fin = obj.find_first_of(",}", p);

	if (fin == string::npos)
		return "";

	return obj.substr(p, fin - p);
}


//fonctions pour trier par id chap score

void TrieParID(vector<Manga>& liste){
    for(size_t i=0; i< liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].id> liste[j].id){
               swap(liste[i],liste[j]);  
            }
           
        
		}
    }
}

void TrieParTitre(vector<Manga>& liste){
    for(size_t i=0;i<liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].titre>liste[j].titre){
                swap(liste[i],liste[j]);
            }
        }
    }
}


void TrieParChapitre(vector<Manga>& liste){
    for(int size_t i=0;i<liste.size();i++){
        for(int size_t j=i+1;i<liste.size();j++){
            if(liste[j].chapitre> liste[j].chapitre){
                swap(liste[i],liste[j]);
            }
        }
    }
}
void TrieParScore(vector<Manga>& liste){
    for(size_t i=0; i< liste.size();i++){
        for(size_t j=i+1;j<liste.size();j++){
            if(liste[i].id> liste[j].id){
               swap(liste[i],liste[j]);  
            }
           
        }
    }
}


int main() {


	vector<Manga> liste;
	cout<<"------Menu d'affichage ------";
	int choix=0;
	do{
	    
	    cout<<"1- trie par id\n"<<endl;
	    cout<<"2- trie par chapitre\n"<<endl;
	    cout<<"3-trie par titre\n"<<endl;
	    cout<<"4-trie par score\n"<<endl;
	    cin>>choix;
	    if(choix==1){
	        TrieParID(liste);
	        afficherTableau(liste);
	    }
	    else if(choix==2){
	        TrieParChapitre(liste);
	        afficherTableau(liste);
	    }
	    else if(choix==3){
	        TrieParTitre(liste);
	        afficherTableau(liste);
	    }
	    if(choix==4){
	        TrieParScore(liste);
	        afficherTableau(liste);
	    }
	}
	while(choix!=0);
	


	

	// Ouverture du fichier JSON
	ifstream fichier("mangas.json");

	if (!fichier.is_open()) {
		cerr << "Erreur : impossible d'ouvrir mangas.json"
		     << endl;
		return 1;
	}

	// Lecture complète du fichier
	stringstream buffer;
	buffer << fichier.rdbuf();

	string REPONSE = buffer.str();

	fichier.close();

	// Recherche du tableau data
	size_t pos = REPONSE.find("\"data\"");

	if (pos == string::npos) {
		cerr << "Erreur : tableau data introuvable."
		     << endl;
		return 1;
	}

	pos = REPONSE.find('[', pos);

	if (pos == string::npos) {
		cerr << "Erreur : tableau JSON invalide."
		     << endl;
		return 1;
	}

	// Lecture des mangas
	while ((pos = REPONSE.find('{', pos)) != string::npos) {

		size_t fin = REPONSE.find('}', pos);

		if (fin == string::npos) {
			cerr << "Erreur : objet JSON invalide."
			     << endl;
			return 1;
		}

		string obj = REPONSE.substr(pos, fin - pos + 1);

		try {
			Manga m;

			m.id = stoi(valeur(obj, "mal_id"));
			m.titre = valeur(obj, "title");
			if (m.titre.empty()) m.titre = "Titre inconnu";

			string ch = valeur(obj, "chapters");

			m.chapitres = (ch == "null" || ch.empty())
			              ? -1
			              : stoi(ch);

			string sc = valeur(obj, "score");
            m.score = (sc == "null" || sc.empty()) ? 0.0 : stod(sc);

			liste.push_back(m);
		}
		catch (const exception& e) {
			cerr << "Erreur de lecture d'un manga : "
			     << e.what() << endl;
		}

		pos = fin + 1;
	}

	// Affichage du tableau
	cout << left
	     << setw(8) << "ID"
	     << setw(38) << "Titre"
	     << setw(10) << "Chap."
	     << "Score\n";

	cout << string(66, '-') << "\n";

	for (const auto& m : liste) {

		string titreAffiche = (m.titre.size() > 35)
		                      ? m.titre.substr(0, 32) + "..."
		                      : m.titre;
							  cout << left
		     << setw(8) << m.id
		     << setw(38) << titreAffiche
		     << setw(10) << (m.chapitres < 0
		                     ? string("?")
		                     : to_string(m.chapitres))
		     << fixed << setprecision(2)
		     << m.score << "\n";
	}

	cout << "\nTotal charge : "
	     << liste.size()
	     << " mangas.\n";

	return 0;
};



	
	
 

	
							  











































































































































































































































































































































































































		
