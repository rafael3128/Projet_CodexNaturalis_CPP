#ifndef PISTESCORE_H
#define PISTESCORE_H

#include <vector>
#include <iostream>
#include <algorithm>
#include "pion.h"

class PisteScore {
private:
    std::vector<Pion*> pions; // Ensemble de pions (vecteur de pointeurs)

public:
    PisteScore() = default;

    // Ajouter un pion
    void ajouterPion(Pion* pion) {
        if (pion != nullptr) {
            pions.push_back(pion);
        }
    }

    // Ajouter des points à un pion
    void ajouterPoints(Pion* pion, int points) {
        if (pion != nullptr) {
            pion->avancer(points);
        }
    }

    // Retrouver un pion (ou son nombre de points) selon sa couleur
    Pion* retrouverPion(CouleurPion couleur) {
        for (auto* pion : pions) {
            if (pion->getCouleur() == couleur) {
                return pion;
            }
        }
        return nullptr; // Retourne nullptr si le pion n'est pas trouvé
    }

    // Vérifier si la fin de partie est déclenchée (>= 20 points)
    bool estFinDePartie() const {
        for (const auto* pion : pions) {
            if (pion->getPosition() >= 20) {
                return true;
            }
        }
        return false;
    }
};


#endif