# MangaManager - Application C++17 (Console & Interface Graphique)

Application complète de gestion d'une bibliothèque de mangas développée en **C++17** selon une architecture orientée objet modulaire (Étapes 1 à 12 + Extension GUI Windows GDI+).

## Fonctionnalités principales
* **Architecture modulaire :** Séparation nette entre le modèle métier (`Manga`, `Personnage`), la gestion des données (`Bibliotheque`), les services (`AudioService`) et l'interface (`Application` / `MangaManagerGUI`).
* **Persistance JSON sécurisée (`nlohmann/json`) :** Chargement tolérant aux valeurs `null` (`std::optional`), ajout, modification, suppression (CRUD complet) et sauvegarde atomique via fichier temporaire (`.tmp`).
* **Recherche & Tri avancés :** Recherche multicritère insensible à la casse, filtrage par genre/statut, recherche globale de personnages et tris par titre, score ou chapitres.
* **Multimédia & Audio :** Ouverture des couvertures et bandes-annonces, lecture audio asynchrone (Play, Pause, Reprise, Arrêt, contrôle du volume).
* **Navigation & Raccourcis :** Disposition dynamique du menu (Horizontal Haut/Bas, Vertical Gauche/Droite mémorisée dans `config.json`) et raccourcis clavier (`F11`, `Échap`, `Q`).
* **Interface Graphique (GUI) :** Fenêtre Windows native sombre avec barre de recherche en temps réel, affichage des couvertures via GDI+ et boutons d'action CRUD.

## Compilation et exécution (Windows / MinGW C++17)

### 1. Version Console complète (Étapes 1 à 12)
```powershell
.\run
```
*(Ou manuellement : `g++ -std=c++17 main.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp Application.cpp AudioService.cpp -o programme && programme.exe`)*

### 2. Version Interface Graphique (Extension GUI)
```powershell
.\run_gui
```
*(Ou manuellement : `g++ -std=c++17 MangaManagerGUI.cpp Manga.cpp Personnage.cpp Bibliotheque.cpp -lgdiplus -lcomctl32 -mwindows -o MangaManagerGUI.exe && MangaManagerGUI.exe`)*
