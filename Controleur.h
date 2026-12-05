#pragma once
#include "Jeu.h"
#include <iostream>
#include <string>
#include <vector>

class Controleur {
private:
    Jeu* jeu;

	// méthodes privés
	// Affichages console
    void afficherEtatGlobal() const;
    void afficherPlateau(const Joueur& joueur) const;
    void afficherMain(const Joueur& joueur) const;
    void afficherMenuTour(const Joueur& joueur) const;
	void afficherPioches() const;

   	// Interactions utilisateur (saisie -> appel aux actions)
    bool demanderEtPoserCarte(unsigned int indexJoueur);
    bool demanderEtPiocher(unsigned int indexJoueur);
    void actionConsulterPlateauAdverse() const;

	void demanderEtChoisirObjectifSecret(Joueur& joueur);


public:
	static std::vector<Joueur*> configurerJoueurs();
	Controleur(Jeu* j) : jeu(j) {}

	~Controleur() = default;

	//Suppression de la copie

	Controleur(const Controleur&) = delete;
	Controleur& operator=(const Controleur&) = delete;

	//Methodes de déroulement du jeu

	void initialiserPartie();
	void lancerBoucleDeJeu();

	//Actions d'un tour
	bool jouerTour(unsigned int indexJoueur);
	bool actionPoserCarte(unsigned int indexJoueur, int indexCarteMain, int x, int y, bool recto);
	bool actionPiocher(unsigned int indexJoueur, int choixPioche);
   
    // Fin de partie
    void calculerScoresFinaux() const;
    void afficherGagnant() const;
};