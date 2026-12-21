#pragma once
#include "exception.h"
#include <random>
#include <algorithm>

template <typename T>
class Pioche {
private:
    T** cartes;
    unsigned int capacite;
    unsigned int nbCartes;

public:
    explicit Pioche(unsigned int tailleMax)
        : cartes(nullptr), capacite(tailleMax), nbCartes(0) {
        if (capacite == 0) {
            throw ExceptionGrave("La capacité d'une pioche doit être strictement positive");
        }
        cartes = new T * [capacite];
        for (unsigned int i = 0; i < capacite; ++i) {
            cartes[i] = nullptr;
        }
    }

    ~Pioche() {
        delete[] cartes;
        cartes = nullptr;
    }

    Pioche(const Pioche&) = delete;
    Pioche& operator=(const Pioche&) = delete;

    bool ajouterCarte(T* carte) {
        if (carte == nullptr) {
            throw ExceptionGrave("Impossible d'ajouter une carte nulle dans la pioche");
        }
        if (nbCartes >= capacite) {
            return false;
        }
        cartes[nbCartes++] = carte;
        return true;
    }

    T* piocher() {
        if (estVide()) {
            return nullptr;
        }
        T* carteTiree = cartes[--nbCartes];
        cartes[nbCartes] = nullptr;
        return carteTiree;
    }

    const T* voirSommet() const {
        return estVide() ? nullptr : cartes[nbCartes - 1];
    }

    bool estVide() const {
        return nbCartes == 0;
    }

    unsigned int getNbCartes() const {
        return nbCartes;
    }

    unsigned int getCapacite() const {
        return capacite;
    }

    void melanger() {
        if (nbCartes <= 1) return;
        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(cartes, cartes + nbCartes, gen);
    }
};
