#pragma once
#include "Jeu.h"
#include "Tybor.h"
#include <iostream>
#include <string>
#include <vector>

class Controleur {
private:
    Jeu* jeu;
    bool modeSolo = false;
    Tybor* tybor = nullptr;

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
	static std::vector<Joueur*> configurerJoueurs(bool& modeSolo, NiveauTybor& niveau);
	Controleur(Jeu* j, bool modeSolo = false, NiveauTybor niveau = NiveauTybor::Normal)
        : jeu(j), modeSolo(modeSolo), tybor(modeSolo ? new Tybor(niveau) : nullptr) {}

	~Controleur() { delete tybor; }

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