#pragma once
#include "PisteScore.h"
#include "Jeu.h"
#include <iostream>
#include <vector>

class Controleur {
private:
	Jeu* jeu; 
	PisteScore pisteScore;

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

	bool jouerTour(Joueur& joueurActuel);
	bool actionPoserCarte(Joueur& joueur, int indexCarteMain, int x, int y, bool recto);
	bool actionPiocher(Joueur& joueur, int choixPioche);

	// affichage
	void Controleur::afficherMain(const Joueur& joueur) const;

	//Fin de partie

	void calculerScoresFinaux();
	void afficherGagnant();

 };
