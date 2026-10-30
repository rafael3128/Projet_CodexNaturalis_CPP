#ifndef PLATEAU_H
#define PLATEAU_H

#include <vector>
#include <cmath>
#include "cartes.h"

class Plateau {
private:
    std::vector<CarteCoins*> cartesActives;

    // Déclarations de toutes les surcharges de comptage
    int compterSymboles(Symbole sym) const;
    int compterSymboles(Ressource r) const;
    int compterSymboles(Objet o) const;

public:
    Plateau() = default;

    CarteCoins* retrouverCarte(int x, int y) const;
    
    // Correction : CarteDorure n'est pas imbriquée dans CarteCoins
    bool verifierCondition(CarteDorure* carteDorure) const;
    
    bool poserCarte(CarteCoins* carte, int x, int y);
};

#endif