#pragma once
#include "Jeu.h"
#include <iostream>
#include <string>

class Controleur {
private:
    Jeu* jeu;

    void afficherEtatTour(const Joueur& joueurActuel) const;

public:
    explicit Controleur(Jeu* j);
    ~Controleur() = default;

    Controleur(const Controleur&) = delete;
    Controleur& operator=(const Controleur&) = delete;

    // Déroulement de la partie
    void initialiserPartie();
    void lancerBoucleDeJeu();

    // Actions d'un tour
    bool jouerTour(unsigned int indexJoueur);
    bool actionPoserCarte(unsigned int indexJoueur, int indexCarteMain, int x, int y, bool recto);
    bool actionPiocher(unsigned int indexJoueur, int choixPioche);

    // Fin de partie
    void calculerScoresFinaux() const;
    void afficherGagnant() const;
};