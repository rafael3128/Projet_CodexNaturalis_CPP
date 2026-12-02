#ifndef PION_H
#define PION_H

#include <string>
#include "exception.h"

enum class CouleurPion { Rouge, Bleu, Vert, Violet};

class Pion {
private:
    CouleurPion couleur;
    int position; // Position sur la piste de score (0 à 29)

public:
    Pion(CouleurPion c) : couleur(c), position(0) {
        switch (c) {
            case CouleurPion::Rouge:
            case CouleurPion::Bleu:
            case CouleurPion::Vert:
            case CouleurPion::Violet:
                break;
            default:
                throw ExceptionGrave("La couleur du pion est invalide");
        }
    }

    CouleurPion getCouleur() const { return couleur; }
    int getPosition() const { return position; }

    void avancer(int points) {
        if (points < 0) {
            throw ExceptionGrave("Le nombre de points à ajouter ne peut pas être négatif");
        }
        if (points >= 29 - position) {
            position = 29;
        } else {
            position += points;
        }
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