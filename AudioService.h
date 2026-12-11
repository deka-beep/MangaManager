#ifndef AUDIOSERVICE_H
#define AUDIOSERVICE_H

#include <string>

class AudioService {
private:
    bool actif;
    int volumeGlobal; // 0 a 100
    int volumePiste;  // 0 a 100
    bool enLecture;
    bool enPause;
    std::string pisteActuelle;

    int bornerVolume(int vol) const;
    void appliquerVolumeWindows() const;

public:
    AudioService();
    ~AudioService();

    void setActif(bool etat);
    bool estActif() const;

    void setVolumeGlobal(int vol);
    int getVolumeGlobal() const;

    void setVolumePiste(int vol);
    int getVolumePiste() const;

    bool jouer(const std::string& cheminFichier, int volPiste = 100, bool pisteActive = true);
    void pause();
    void reprendre();
    void arreter();
    void afficherEtat() const;
};

#endif