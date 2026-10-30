#include "Plateau.h"

// Retrouver une carte par ses coordonnées
CarteCoins* Plateau::retrouverCarte(int x, int y) const {
    for (auto* carte : cartesActives) {
        if (carte->getPosx() == x && carte->getPosy() == y) {
            return carte;
        }
    }
    return nullptr;
}

// Vérifier si la case est vide pour quand on voudra poser une carte à ces coordonnées
bool Plateau::estCaseLibre(int x, int y) const {
    return retrouverCarte(x, y) == nullptr;
}

// Vérifier l'adjacence en diagonale
bool Plateau::estAdjacente(int x, int y) const {
    if (cartesActives.empty()) {
        return true; // Premier placement (ex: carte de départ)
    }

    for (auto* c : cartesActives) {
        int cx = c->getPosx();
        int cy = c->getPosy();
        if (std::abs(x - cx) == 1 && std::abs(y - cy) == 1) {
            return true; //une carte adjacente en diagonale est suffisant pour passer à l'étape suivante 
        }
    }
    return false;
}

// Vérifier les coins recouverts
bool Plateau::verifierCoins(int x, int y) const {
    // à faire
}

// Compter le nombre de symboles d'une ressource spécifique sur tout le plateau
int Plateau::compterSymboles(Ressource r) const {
   //à faire
}

// Vérifier si la condition de la CarteDorure est remplie sur le plateau
bool Plateau::verifierCondition(CarteDorure* carteDorure) const {
    if (carteDorure == nullptr) {
        return false;
    }

    // Pour chaque ressource requise pour poser la carte dorée
    for (Ressource r : carteDorure->getConditionPlacement()) {
        //utilisation de la fonction compterSymboles
        if(compterSymboles(r) < ) return false;
    }
    return true;
}

// Validation globale de l'emplacement
bool Plateau::estEmplacementValide(CarteCoins* carte, int x, int y) {
    if (carte == nullptr || !estCaseLibre(x, y)) {
        return false;
    }

    if (!cartesActives.empty()) {
        if (!estAdjacente(x, y) || !verifierCoins(x, y)) {
            return false;
        }
    }

    // Si c'est une CarteDorure, on délègue la vérification de la condition au Plateau lui-même
    CarteDorure* carteDorure = dynamic_cast<CarteDorure*>(carte);//si c'est pas une carte dorure ça envoie un nullptr
    if (carteDorure != nullptr) {
        if (!verifierCondition(carteDorure)) {
            return false; // Condition de ressources n'est pas satisfaite
        }
    }

    return true;
}

// Poser la carte
bool Plateau::poserCarte(CarteCoins* carte, int x, int y) {
    if (!estEmplacementValide(carte, x, y)) {
        return false;
    }
    cartesActives.push_back(carte);
    return true;
}
