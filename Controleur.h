#pragma once
#include "Jeu.h"
#include <iostream>
#include <string>

class Controleur {
private:
    Jeu* jeu;

	// méthodes privés
	// Affichages console
    void afficherEtatGlobal() const;
    void afficherPlateau(const Joueur& joueur) const;
    void afficherMain(const Joueur& joueur) const;
    void afficherMenuTour(const Joueur& joueur) const;

    // Interactions utilisateur (saisie -> appel aux actions)
    bool demanderEtPoserCarte(Joueur& joueur);
    bool demanderEtPiocher(Joueur& joueur);
    void actionConsulterPlateauAdverse() const;




public:
	Controleur(Jeu* j) : jeu(j) {}

	~Controleur() = default;

	//Suppression de la copie

	Controleur(const Controleur&) = delete;
	Controleur& operator=(const Controleur&) = delete;

	//Methodes de déroulement du jeu

	void initialiserPartie();
	void lancerBoucleDeJeu();

	//Actions d'un tour

    Controleur(const Controleur&) = delete;
    Controleur& operator=(const Controleur&) = delete;

	// affichage
	void Controleur::afficherMain(const Joueur& joueur) const;

	//Fin de partie

	void calculerScoresFinaux();
	void afficherGagnant();

    // Fin de partie
    void calculerScoresFinaux() const;
    void afficherGagnant() const;
};