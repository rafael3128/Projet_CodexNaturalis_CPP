#ifndef PION_H
#define PION_H

#include <string>

enum class CouleurPion { Rouge, Bleu, Vert, Violet};

class Pion {
private:
    CouleurPion couleur;
    int position; // Position sur la piste de score (0 à 29)

public:
    Pion(CouleurPion c) : couleur(c), position(0) {}
    ~Pion() = default;

    CouleurPion getCouleur() const { return couleur; }
    int getPosition() const { return position; }

    void avancer(int points) {
        position += points;
        if (position > 29) position = 29; // Le score max sur la piste est 29; on s'occupe pas de terminer le jeu ici
    }

    std::string getCouleurString() const {
        switch (couleur) {
            case CouleurPion::Rouge: return "Rouge";
            case CouleurPion::Bleu:  return "Bleu";
            case CouleurPion::Vert:  return "Vert";
            case CouleurPion::Violet: return "Violet";
            default: return "Inconnu";
        }
    }
};

#endif