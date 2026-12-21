#pragma once
#include "joueur.h"
#include "Pioche.h"
#include "PisteScore.h"
#include "cartes.h"
#include <array>

class Jeu {
private:
    Joueur** joueurs;
    unsigned int nbJoueurs;

    Pioche<CarteRessource> piocheRessource;
    Pioche<CarteDorure> piocheDorure;
    Pioche<CarteObjectif> piocheObjectif;
    std::array<CarteRessource*, 2> ressourcesVisibles = { nullptr, nullptr }; // pour avoir acces au deux cartes de pioches
    std::array<CarteDorure*, 2> doruresVisibles = { nullptr, nullptr }; // pour avoir acces au deux cartes
    PisteScore pisteScore;

    unsigned int joueurCourant;
    CarteObjectif** objectifsCommuns;
    unsigned int nbObjectifsCommuns;

    bool dernierTourActif = false;
    bool dernierTourAcheve = false;
    unsigned int toursRestantsDernierTour = 0;

    void validerIndexJoueur(unsigned int index) const;

public:
    Jeu(Joueur** j,
        unsigned int nb,
        unsigned int jc,
        CarteObjectif** objCommuns = nullptr,
        unsigned int nbObj = 0);

    ~Jeu() = default;

    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    Joueur& getJoueurCourant();
    const Joueur& getJoueurCourant() const;

    unsigned int getIndexJoueurCourant() const { return joueurCourant; }

    Joueur& getJoueur(unsigned int index);
    const Joueur& getJoueur(unsigned int index) const;

    unsigned int getNbJoueurs() const { return nbJoueurs; }

    PisteScore& getPisteScore() { return pisteScore; }
    const PisteScore& getPisteScore() const { return pisteScore; }

    unsigned int getNbObjectifsCommuns() const { return nbObjectifsCommuns; }
    CarteObjectif* getObjectifCommun(unsigned int index) const;

    // Source unique de vérité pour l'attribution de points en cours de partie
    void attribuerPoints(unsigned int indexJoueur, int points);

    // Déclenche le dernier tour si un joueur atteint >= 20 points
    void verifierDeclenchementFin(bool declencheParTybor = false);

    bool estDernierTour() const;
    void notifierFinTourJoueur();
    Joueur& changerJoueurCourant();

    CarteRessource* piocherRessource();
    CarteDorure* piocherDorure();
    bool ressourcesVides() const;
    bool doruresVides() const;

    // Retourne les 2 premières cartes de chaque pioche face visible en début de partie
    void initialiserCartesVisibles();

    CarteRessource* getRessourceVisible(unsigned int idx) const;
    CarteDorure* getDorureVisible(unsigned int idx) const;

    const CarteRessource* getSommetPiocheRessource() const;
    const CarteDorure* getSommetPiocheDorure() const;

    unsigned int getNbCartesRessource() const;
    unsigned int getNbCartesDorure() const;

    // Prend une carte visible et la remplace automatiquement par le dessus de sa pioche
    CarteRessource* prendreRessourceVisible(unsigned int idx);
    CarteDorure* prendreDorureVisible(unsigned int idx);

    bool aucuneCarteAPiocher() const;

    bool ajouterCarteRessource(CarteRessource* c);
    bool ajouterCarteDorure(CarteDorure* c);

    CarteObjectif* piocherObjectif();
    bool objectifsVides() const;
    bool ajouterCarteObjectif(CarteObjectif* c);

    void melangerPioches();
    bool estTerminee() const;
};
