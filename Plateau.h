#ifndef PLATEAU_H
#define PLATEAU_H

#include <vector>
#include <cmath>
#include "cartes.h"

class Plateau {
private:
    std::vector<CarteCoins*> cartesActives;

    // Méthodes utilitaires privées
    bool estCaseLibre(int x, int y) const;
    bool estAdjacente(int x, int y) const;
    bool verifierCoins(int x, int y) const;
    
    int compterSymboles(Ressource r) const;

public:
    Plateau() = default;

    CarteCoins* retrouverCarte(int x, int y) const;
    
    // La vérification de la condition dorée est gérée ici par le Plateau
    bool verifierCondition(CarteDorure* carteDorure) const;
    
    bool estEmplacementValide(CarteCoins* carte, int x, int y);
    bool poserCarte(CarteCoins* carte, int x, int y);
};

#endif