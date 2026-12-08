#include "AudioService.h"
#include <iostream>
#include <filesystem>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
typedef unsigned long (__stdcall *MciFunc)(const char*, char*, unsigned int, void*);
static void envoyerCommandeMCI(const std::string& cmd) {
    static HMODULE hWinmm = LoadLibraryA("winmm.dll");
    static MciFunc pMci = hWinmm ? (MciFunc)GetProcAddress(hWinmm, "mciSendStringA") : nullptr;
    if (pMci) pMci(cmd.c_str(), nullptr, 0, nullptr);
}
#endif

using namespace std;

AudioService::AudioService()
    : actif(true), volumeGlobal(80), volumePiste(100), enLecture(false), enPause(false) {}

AudioService::~AudioService() {
    arreter();
}

int AudioService::bornerVolume(int vol) const {
    return max(0, min(100, vol));
}

void AudioService::appliquerVolumeWindows() const {
#ifdef _WIN32
    if (!enLecture) return;
    // Combine le volume global et le volume de la piste (echelle Windows MCI : 0 a 1000)
    int volEffectif = actif ? (volumeGlobal * volumePiste) / 100 : 0;
    int volMCI = volEffectif * 10;
    envoyerCommandeMCI("setaudio manga_bgm volume to " + to_string(volMCI));
#endif
}

void AudioService::setActif(bool etat) {
    actif = etat;
    cout << "[Audio] Son " << (actif ? "active" : "desactive") << ".\n";
    if (!actif && enLecture) {
        pause();
    } else if (actif && enPause) {
        reprendre();
    }
    appliquerVolumeWindows();
}

bool AudioService::estActif() const { return actif; }

void AudioService::setVolumeGlobal(int vol) {
    if (vol < 0 || vol > 100) {
        cout << "[Audio] Volume borne entre 0 et 100.\n";
    }
    volumeGlobal = bornerVolume(vol);
    appliquerVolumeWindows();
    cout << "[Audio] Volume global regle a " << volumeGlobal << "%.\n";
}

int AudioService::getVolumeGlobal() const { return volumeGlobal; }

void AudioService::setVolumePiste(int vol) {
    if (vol < 0 || vol > 100) {
        cout << "[Audio] Volume de piste borne entre 0 et 100.\n";
    }
    volumePiste = bornerVolume(vol);
    appliquerVolumeWindows();
    cout << "[Audio] Volume de la piste regle a " << volumePiste << "%.\n";
}

int AudioService::getVolumePiste() const { return volumePiste; }

bool AudioService::jouer(const string& cheminFichier, int volPiste, bool pisteActive) {
    arreter();

    if (!actif || !pisteActive) {
        cout << "[Audio] Lecture ignoree : le son est desactive.\n";
        return false;
    }
    if (cheminFichier.empty()) {
        cout << "[Audio] Aucune piste audio associee a ce manga.\n";
        return false;
    }
    namespace fs = std::filesystem;
    if (!fs::exists(cheminFichier) || !fs::is_regular_file(cheminFichier)) {
        cout << "[Audio] Erreur : fichier audio introuvable ou illisible (" << cheminFichier << ").\n";
        return false;
    }

    volumePiste = bornerVolume(volPiste);
    pisteActuelle = cheminFichier;

#ifdef _WIN32
    envoyerCommandeMCI("open \"" + cheminFichier + "\" alias manga_bgm");
    envoyerCommandeMCI("play manga_bgm");
    enLecture = true;
    enPause = false;
    appliquerVolumeWindows();
    cout << "[Audio] Lecture en cours : " << cheminFichier
         << " (Global: " << volumeGlobal << "%, Piste: " << volumePiste << "%)\n";
    return true;
#else
    cout << "[Audio] Simulation lecture : " << cheminFichier << "\n";
    enLecture = true;
    return true;
#endif
}

void AudioService::pause() {
    if (!enLecture || enPause) {
        cout << "[Audio] Aucune lecture active a mettre en pause.\n";
        return;
    }
#ifdef _WIN32
    envoyerCommandeMCI("pause manga_bgm");
#endif
    enPause = true;
    cout << "[Audio] Lecture en pause.\n";
}

void AudioService::reprendre() {
    if (!enLecture || !enPause) {
        cout << "[Audio] Aucune piste en pause a reprendre.\n";
        return;
    }
#ifdef _WIN32
    envoyerCommandeMCI("resume manga_bgm");
#endif
    enPause = false;
    cout << "[Audio] Reprise de la lecture.\n";
}

void AudioService::arreter() {
    if (!enLecture && pisteActuelle.empty()) return;
#ifdef _WIN32
    envoyerCommandeMCI("stop manga_bgm");
    envoyerCommandeMCI("close manga_bgm");
#endif
    enLecture = false;
    enPause = false;
    pisteActuelle.clear();
    cout << "[Audio] Lecture arretee et ressource liberee.\n";
}

void AudioService::afficherEtat() const {
    cout << "[Etat Audio] Actif: " << (actif ? "Oui" : "Non")
         << " | Vol. Global: " << volumeGlobal << "%"
         << " | Vol. Piste: " << volumePiste << "%"
         << " | Statut: " << (!enLecture ? "Arrete" : (enPause ? "En pause" : "En lecture")) << "\n";
}