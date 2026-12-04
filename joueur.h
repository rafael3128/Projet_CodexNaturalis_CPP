#pragma once
#include <iostream>
#include<string>
#include <stdexcept>
#include <vector>
#include"Plateau.h"
#include"cartes.h"
#include"Pioche.h"
#include"pion.h"


// 

// ---------------- Classe joueur et Main ------------------

class Plateau;
class Carte;
class Main;
class Pioche;
class CarteObjectif;
class Pion;


// ------------------- JOUEUR---------------------
class Joueur{
    private:
        size_t id;
        std::string nom;
        int score;
        Plateau* plateau; //pointe sur le plateau du joueur
        Main* main; // pointe sur la main du joueur
        Pion* pion; // pointe sur le pion associé

    public:
        // Constructeur de Joueur : construit également sa main et son plateau
        Joueur(size_t id, const std::string& nom, CouleurPion c); // la couleur est passé en argument pour le pion

        //Destructeur de Joueur : plateau et main également
        ~Joueur();

        // Interdiction de la copie et affectation
        Joueur(const Joueur&) = delete;
        Joueur& operator=(const Joueur&) = delete;

        // Les getteurs
        size_t getId() const { return id; }
        const std::string& getNom() const { return nom; }
        int getScore() const { return score; }
        Main& getMain() const { return *main; }
        Plateau& getPlateau() const { return *plateau; }
        Pion& getPion() const {return *pion; }

        // Les méthodes
        void majScore(int point);
        int calculScoreFinal();
};

// ---------------------- MAIN --------------------------

class Main{
    private:
        int maxCarte;
        int nbCarte;
        Carte ** carteMain;
        std::vector<CarteObjectif*> cartesObjectifsCommuns;
        CarteObjectif * carteObjectifSecret;
    public:
        // Constructeur de main : aucune carte à la base, se remplira en début de partie
        Main(): maxCarte(3), nbCarte(0), carteMain(new Carte*[maxCarte]{}), carteObjectifSecret(nullptr){}

        // Destructeur de main : ne détruit pas les cartes, uniquement le tableau qui les contient
        ~Main(){
            delete[] carteMain;
        }

        // Interdiction de la copie et affectation
        Main(const Main&) = delete;
        Main& operator=(const Main&) = delete;

        // getteurs
        int getNbCarte() const{return nbCarte;}
        int getMaxCarte() const{return maxCarte;}
        Carte ** getCarteMain() const{return carteMain;}
        const std::vector<CarteObjectif*>& getCartesObjectifsCommuns() const {return cartesObjectifsCommuns;}
        const CarteObjectif *getCarteObjectifSecret() const{return carteObjectifSecret;}

        // méthodes
        void ajouter_carte_main(Carte *c );
        void main_depart(Pioche& pioche);
        const Carte* retirer_carte_main(int indice);

        void ajouter_carte_objectif_commun(CarteObjectif *c);
        void ajouter_carte_objectif_secret(CarteObjectif *c);

        //affichage
        void afficher(std::ostream& sortie = std::cout) const;
};