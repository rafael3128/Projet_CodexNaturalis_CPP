#pragma once
#include "Joueur.h"
#include "Pioche.h"

class Jeu {
private:
    Joueur** joueurs;
    unsigned int nbJoueurs;

    Pioche piocheRessource;
    Pioche piocheDorure;

    unsigned int joueurCourant;
    CarteObjectif** objectifs;

    bool dernierTourActif = false;
    bool dernierTourAcheve = false;
    unsigned int toursRestantsDernierTour = 0;

public:
    Jeu(Joueur** j,
        unsigned int nb,
        unsigned int jc,
        CarteObjectif** ob)
        : joueurs(j),
        nbJoueurs(nb),
        piocheRessource(40, TypePioche::RESSOURCES),
        piocheDorure(40, TypePioche::DORURE),
        joueurCourant(jc),
        objectifs(ob) {
    }

    Joueur& getJoueurCourant() {
        return *joueurs[joueurCourant];
    }

    const Joueur& getJoueurCourant() const {
        return *joueurs[joueurCourant];
    }

    Joueur& getJoueur(unsigned int index) {
        return *joueurs[index];
    }

    const Joueur& getJoueur(unsigned int index) const {
        return *joueurs[index];
    }

    unsigned int getNbJoueurs() const {
        return nbJoueurs;
    }

    // À appeler après un gain de points : déclenche le dernier tour si un joueur atteint >= 20 pts
    void verifierDeclenchementFin() {
        if (!dernierTourActif) {
            for (unsigned int i = 0; i < nbJoueurs; ++i) {
                if (joueurs[i] != nullptr && joueurs[i]->getScore() >= 20) {
                    dernierTourActif = true;
                    // Tous les autres joueurs doivent encore jouer ce tour ;
                    // si le dernier joueur de la manche atteint 20 pts, le tour s'achève à la fin de son tour
                    toursRestantsDernierTour = (nbJoueurs > 0) ? (nbJoueurs - 1) : 0;
                    break;
                }
            }
        }
    }

    bool estDernierTour() const {
        return dernierTourActif && !dernierTourAcheve;
    }

    // À appeler à la fin du tour d'un joueur (juste avant ou après changerJoueurCourant())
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
        return *joueurs[joueurCourant];
    }

    Carte* piocherRessource() {
        return piocheRessource.piocher();
    }

    Carte* piocherDorure() {
        return piocheDorure.piocher();
    }

    bool ressourcesVides() const {
        return piocheRessource.estVide();
    }

    bool doruresVides() const {
        return piocheDorure.estVide();
    }

    bool ajouterCarteRessource(Carte* c) {
        return piocheRessource.ajouterCarte(c);
    }

    bool ajouterCarteDorure(Carte* c) {
        return piocheDorure.ajouterCarte(c);
    }

    void melangerPioches() {
        piocheRessource.melanger();
        piocheDorure.melanger();
    }

    bool estTerminee() const {
        return dernierTourAcheve || (ressourcesVides() && doruresVides());
    }
};