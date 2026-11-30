#pragma once
#include "PisteScore.h"
#include "Jeu.h"
#include <iostream>
#include <vector>

class Controleur {
private:
	Jeu* jeu; 
	PisteScore pisteScore;

public:
	Controleur(Jeu* j) : jeu(j) {}

	~Controleur() = default;

	//Suppression de la copie

	Controleur(const Controleur&) = delete;
	Controleur& operator=(const Controleur&) = delete;

	//Methodes de déroulement du jeu

	void initialiserPartir();
	void lancerBoucleDeJeu();

	//Actions d'un tour

	bool jouerTour(Joueur& joueurActuel);
	bool actionPoserCarte(Joueur& joueur, int indexCarteMain, int x, int y, bool recto);
	bool actionPiocher(Joueur& joueur, int choixPioche);

	//Fin de partie

	void calculerScoreFinaux();
	void afficherGagnant();

 };
