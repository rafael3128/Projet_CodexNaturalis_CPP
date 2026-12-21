#ifndef PLATEAU_H
#define PLATEAU_H

#include <cstddef>
#include <vector>
#include "cartes.h"

class Plateau {
private:
    std::vector<CarteCoins*> cartesActives;

    int compterSymboles(Symbole sym) const;
    int compterSymboles(Ressource r) const;
    int compterSymboles(Objet o) const;
    int calculerScorePlacement(const CarteCoins* carte, std::size_t nbCoinsCouverts) const;
    int evaluerObjectifSymboles(const CarteObjectif* carte) const;
    int evaluerObjectifSchema(const CarteObjectif* carte) const;
public:
    Plateau() = default;

    // --- Patrons Iterator ---
    class Iterator {
    private:
        typename std::vector<CarteCoins*>::iterator current;
    public:
        explicit Iterator(typename std::vector<CarteCoins*>::iterator it) : current(it) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        Iterator& operator++() { ++current; return *this; }
        CarteCoins* operator*() const { return *current; }
    };

    class ConstIterator {
    private:
        typename std::vector<CarteCoins*>::const_iterator current;
    public:
        explicit ConstIterator(typename std::vector<CarteCoins*>::const_iterator it) : current(it) {}
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
        ConstIterator& operator++() { ++current; return *this; }
        const CarteCoins* operator*() const { return *current; }
    };

    Iterator begin() { return Iterator(cartesActives.begin()); }
    Iterator end() { return Iterator(cartesActives.end()); }
    ConstIterator begin() const { return ConstIterator(cartesActives.begin()); }
    ConstIterator end() const { return ConstIterator(cartesActives.end()); }
    // ----------------------

    CarteCoins* retrouverCarte(int x, int y) const;
    bool peutPoserA(int x, int y) const;
    bool verifierCondition(CarteDorure* carteDorure) const;
    
    // Modification du type de retour : int au lieu de bool
    int poserCarte(CarteCoins* carte, int x, int y);

    
    //Calculer le score
    int evaluerObjectif(const CarteObjectif *carte) const;
    void afficher(std::ostream& sortie) const;
};

#endif