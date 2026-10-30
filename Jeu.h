#pragma once
#include "Joueur.h"
#include "Pioche.h"

class Jeu {

    Joueur** joueurs;
    unsigned int nbJoueurs;

    Pioche piocheRessource;
    Pioche piocheDorure;

    unsigned int joueurCourant;

    CarteObjectif** objectifs;

public:

    Jeu(Joueur** j,
        unsigned int nb,
        unsigned int jc,
        CarteObjectif** ob)
        :
        joueurs(j),
        nbJoueurs(nb),
        piocheRessource(40, TypePioche::RESSOURCES),
        piocheDorure(40, TypePioche::DORURE),
        joueurCourant(jc),
        objectifs(ob)
    {
    }

    Joueur& getJoueurCourant() {
        return *joueurs[joueurCourant];
    }

    Joueur& changerJoueurCourant() {
        joueurCourant = (joueurCourant + 1) % nbJoueurs;
        return *joueurs[joueurCourant];
    }

    unsigned int getNbJoueurs() const {
        return nbJoueurs;
    }
};
