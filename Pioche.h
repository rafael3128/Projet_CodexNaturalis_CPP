#pragma once
#include "cartes.h"
#include <random>
#include <algorithm>
#include <stdexcept>

enum class TypePioche {
    RESSOURCES,
    DORURE
};

class Pioche {
private:
    Carte** cartes;
    unsigned int capacite;
    unsigned int nbCartes;
    TypePioche type;

public:
    Pioche(unsigned int tailleMax, TypePioche t)
        : cartes(nullptr), capacite(tailleMax), nbCartes(0), type(t) {
        if (capacite > 0) {
            cartes = new Carte * [capacite];
            for (unsigned int i = 0; i < capacite; ++i) {
                cartes[i] = nullptr;
            }
        }
    }

    ~Pioche() {
        delete[] cartes;
    }

    Pioche(const Pioche&) = delete;
    Pioche& operator=(const Pioche&) = delete;

    bool ajouterCarte(Carte* carte) {
        if (carte == nullptr || nbCartes >= capacite) {
            return false;
        }
        cartes[nbCartes++] = carte;
        return true;
    }

    Carte* piocher() {
        if (estVide()) {
            return nullptr;
        }
        Carte* carteTiree = cartes[--nbCartes];
        cartes[nbCartes] = nullptr;
        return carteTiree;
    }

    bool estVide() const {
        return nbCartes == 0;
    }

    unsigned int getNbCartes() const {
        return nbCartes;
    }

    void melanger() {
        if (nbCartes <= 1) return;
        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(cartes, cartes + nbCartes, gen);
    }

    TypePioche getType() const {
        return type;
    }
};
