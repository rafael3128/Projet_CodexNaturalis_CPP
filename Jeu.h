#pragma once
#include "joueur.h"
#include "Pioche.h"
#include "PisteScore.h"
#include "exception.h"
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

    void validerIndexJoueur(unsigned int index) const {
        if (joueurs == nullptr || index >= nbJoueurs || joueurs[index] == nullptr) {
            throw ExceptionGrave("Index de joueur invalide ou joueur non initialisé dans Jeu");
        }
    }

    template <typename T>
    T* prendreVisible(std::array<T*, 2>& visibles, Pioche<T>& pioche, unsigned int idx) {
        if (idx >= visibles.size() || visibles[idx] == nullptr) return nullptr;
        T* prise = visibles[idx];
        visibles[idx] = pioche.estVide() ? nullptr : pioche.piocher();
        return prise;
    }

public:
    Jeu(Joueur** j,
        unsigned int nb,
        unsigned int jc,
        CarteObjectif** objCommuns = nullptr,
        unsigned int nbObj = 0)
        : joueurs(j),
        nbJoueurs(nb),
        piocheRessource(40),
        piocheDorure(40),
        piocheObjectif(16),
        pisteScore(),
        joueurCourant(jc),
        objectifsCommuns(objCommuns),
        nbObjectifsCommuns(nbObj) {
        if (joueurs == nullptr || nbJoueurs == 0) {
            throw ExceptionGrave("Impossible d'initialiser Jeu sans joueurs valides");
        }
        if (joueurCourant >= nbJoueurs) {
            throw ExceptionGrave("Indice du joueur courant hors limites");
        }

        for (unsigned int i = 0; i < nbJoueurs; ++i) {
            if (joueurs[i] == nullptr) {
                throw ExceptionGrave("Un des pointeurs de joueur passé à Jeu est nul");
            }
            pisteScore.ajouterPion(&joueurs[i]->getPion());
        }
    }

    ~Jeu() = default;

    Jeu(const Jeu&) = delete;
    Jeu& operator=(const Jeu&) = delete;

    Joueur& getJoueurCourant() {
        validerIndexJoueur(joueurCourant);
        return *joueurs[joueurCourant];
    }

    const Joueur& getJoueurCourant() const {
        validerIndexJoueur(joueurCourant);
        return *joueurs[joueurCourant];
    }

    unsigned int getIndexJoueurCourant() const {
        return joueurCourant;
    }

    Joueur& getJoueur(unsigned int index) {
        validerIndexJoueur(index);
        return *joueurs[index];
    }

    const Joueur& getJoueur(unsigned int index) const {
        validerIndexJoueur(index);
        return *joueurs[index];
    }

    unsigned int getNbJoueurs() const {
        return nbJoueurs;
    }

    PisteScore& getPisteScore() {
        return pisteScore;
    }

    const PisteScore& getPisteScore() const {
        return pisteScore;
    }

    unsigned int getNbObjectifsCommuns() const {
        return nbObjectifsCommuns;
    }

    CarteObjectif* getObjectifCommun(unsigned int index) const {
        if (objectifsCommuns == nullptr || index >= nbObjectifsCommuns) {
            throw ExceptionGrave("Index d'objectif commun invalide");
        }
        return objectifsCommuns[index];
    }

    // Source unique de vérité pour l'attribution de points en cours de partie
    void attribuerPoints(unsigned int indexJoueur, int points) {
        validerIndexJoueur(indexJoueur);
        if (points <= 0) return;

        Joueur& joueur = *joueurs[indexJoueur];
        joueur.majScore(points);

        Pion* pion = pisteScore.retrouverPion(joueur.getPion().getCouleur());
        if (pion == nullptr) {
            throw ExceptionGrave("Pion introuvable sur la piste de score pour le joueur");
        }
        pisteScore.ajouterPoints(pion, points);
        verifierDeclenchementFin();
    }

    // Déclenche le dernier tour si un joueur atteint >= 20 points
    void verifierDeclenchementFin() {
        if (!dernierTourActif && pisteScore.estFinDePartie()) {
            dernierTourActif = true;
            toursRestantsDernierTour = (nbJoueurs > 0) ? (nbJoueurs - 1) : 0;
        }
    }

    bool estDernierTour() const {
        return dernierTourActif && !dernierTourAcheve;
    }

    void notifierFinTourJoueur() {
        if (dernierTourActif && !dernierTourAcheve) {
            if (toursRestantsDernierTour == 0) {
                dernierTourAcheve = true;
            }
            else {
                --toursRestantsDernierTour;
            }
        }
    }

    Joueur& changerJoueurCourant() {
        notifierFinTourJoueur();
        joueurCourant = (joueurCourant + 1) % nbJoueurs;
        return getJoueurCourant();
    }

    CarteRessource* piocherRessource() {
        return piocheRessource.piocher();
    }

    CarteDorure* piocherDorure() {
        return piocheDorure.piocher();
    }

    bool ressourcesVides() const {
        return piocheRessource.estVide();
    }

    bool doruresVides() const {
        return piocheDorure.estVide();
    }

    // Retourne les 2 premières cartes de chaque pioche face visible en début de partie
    void initialiserCartesVisibles() {
        for (unsigned int i = 0; i < 2; ++i) {
            if (!piocheRessource.estVide()) ressourcesVisibles[i] = piocheRessource.piocher();
            if (!piocheDorure.estVide())    doruresVisibles[i] = piocheDorure.piocher();
        }
    }


    CarteRessource* getRessourceVisible(unsigned int idx) const {
        return (idx < 2) ? ressourcesVisibles[idx] : nullptr;
    }

    CarteDorure* getDorureVisible(unsigned int idx) const {
        return (idx < 2) ? doruresVisibles[idx] : nullptr;
    }

    unsigned int getNbCartesRessource() const { return piocheRessource.getNbCartes(); }
    unsigned int getNbCartesDorure() const    { return piocheDorure.getNbCartes(); }

    // Prend une carte visible et la remplace automatiquement par le dessus de sa pioche
    CarteRessource* prendreRessourceVisible(unsigned int idx) {
        return prendreVisible(ressourcesVisibles, piocheRessource, idx);
    }

    CarteDorure* prendreDorureVisible(unsigned int idx) {
        return prendreVisible(doruresVisibles, piocheDorure, idx);
    }



    bool aucuneCarteAPiocher() const {
        return ressourcesVides() && doruresVides()
            && ressourcesVisibles[0] == nullptr && ressourcesVisibles[1] == nullptr
            && doruresVisibles[0] == nullptr && doruresVisibles[1] == nullptr;
    }


    bool ajouterCarteRessource(CarteRessource* c) {
        return piocheRessource.ajouterCarte(c);
    }

    bool ajouterCarteDorure(CarteDorure* c) {
        return piocheDorure.ajouterCarte(c);
    }

    CarteObjectif* piocherObjectif() {
    return piocheObjectif.piocher();
    }

    bool objectifsVides() const {
        return piocheObjectif.estVide();
    }

    bool ajouterCarteObjectif(CarteObjectif* c) {
        return piocheObjectif.ajouterCarte(c);
    }

    void melangerPioches() {
        piocheRessource.melanger();
        piocheDorure.melanger();
        piocheObjectif.melanger();
    }

    bool estTerminee() const {
        return dernierTourAcheve || aucuneCarteAPiocher();
    }
};