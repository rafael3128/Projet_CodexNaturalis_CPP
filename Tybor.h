#pragma once

#include <unordered_map>
#include "cartes.h"
#include "pion.h"

class Jeu;

enum class NiveauTybor {
    Facile,
    Normal,
    Difficile
};

class Tybor {
private:
    Pion pion;
    std::unordered_map<Ressource, unsigned int> ressources;
    unsigned int score = 0;
    NiveauTybor niveau;

    static Ressource ressourceDeCouleur(Couleur couleur);

    bool possedeLesRessources(
        const std::unordered_map<Ressource, int>& exigences
    ) const;

    bool correspondAUnObjectifCommun(
        const Jeu& jeu,
        const CarteDorure& dorure
    ) const;

    bool correspondObjet(const CarteObjectif& objectif,
                         const CarteDorure& dorure) const;
    bool correspondRessource(const CarteObjectif& objectif,
                             const CarteDorure& dorure) const;
    bool correspondSchema(const CarteObjectif& objectif,
                          const CarteDorure& dorure) const;

public:
    explicit Tybor(NiveauTybor niveau);

    void initialiser(Jeu& jeu);
    void jouerTour(Jeu& jeu);
    void ajouterRessource(Ressource ressource);
    void ajouterPoints(Jeu& jeu, unsigned int points);

    unsigned int getScore() const { return score; }
    Pion& getPion() { return pion; }
    const Pion& getPion() const { return pion; }

    void afficherRessources(std::ostream& sortie) const;
};
