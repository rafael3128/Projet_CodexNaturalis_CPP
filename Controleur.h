#pragma once
#include "Jeu.h"
#include "Tybor.h"
#include <iostream>
#include <string>
#include <vector>

class Controleur {
private:
    // Ressources possédées par Controleur pour la partie en cours
    std::vector<CarteObjectif*> objectifs;
    std::vector<CarteDepart*> departs;
    std::vector<CarteRessource*> ressources;
    std::vector<CarteDorure*> dorures;
    std::vector<Joueur*> joueurs;
    CarteObjectif* objectifsCommuns[2] = { nullptr, nullptr };

    Jeu* jeu = nullptr;
    bool modeSolo = false;
    Tybor* tybor = nullptr;
    bool partieEnCours = false;

    // Gestion du cycle de vie d'une partie
    void creerNouvellePartie();
    void detruirePartie();
    int afficherMenuAccueil() const;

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
    void demanderEtPoserCarteDepart(Joueur& joueur, CarteDepart* carteDepart);
    void demanderEtChoisirObjectifSecret(Joueur& joueur);

public:
    static std::vector<Joueur*> configurerJoueurs(bool& modeSolo, NiveauTybor& niveau);

    Controleur() = default;
    ~Controleur() { detruirePartie(); }

    // Suppression de la copie
    Controleur(const Controleur&) = delete;
    Controleur& operator=(const Controleur&) = delete;

    // Point d'entrée principal (écran d'accueil -> nouvelle partie / reprendre / quitter)
    void lancerApplication();

    // Méthodes de déroulement du jeu
    void initialiserPartie();
    bool lancerBoucleDeJeu();

    // Actions d'un tour
    bool jouerTour(unsigned int indexJoueur);
    bool actionPoserCarte(unsigned int indexJoueur, int indexCarteMain, int x, int y, bool recto);
    bool actionPiocher(unsigned int indexJoueur, int choixPioche);

    // Fin de partie
    void calculerScoresFinaux() const;
    void afficherGagnant() const;
};
