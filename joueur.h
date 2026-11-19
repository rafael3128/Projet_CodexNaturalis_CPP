#pragma once
#include<string>
#include <stdexcept>
#include"Plateau.h"
#include"cartes.h"
#include"Pioche.h"


// 

// ---------------- Classe joueur et Main ------------------

class Plateau;
class Carte;
class Main;
class Pioche;
class CarteObjectif;

enum Couleur {
    ROUGE,   // Par défaut = 0
    VERT,     // Par défaut = 1
    BLEU,     // Par défaut = 2
    JAUNE,    // Par défaut = 3 
    VIOLET    // Par défaut = 4
};

// ------------------- JOUEUR---------------------
class Joueur{
    private:
        size_t id;
        std::string nom;
        Couleur couleur;
        int score;
        Plateau* plateau; //pointera sur le plateau du joueur
        Main* main; // pointera sur la main du joueur

    public:
        // Constructeur de Joueur : construit également sa main et son plateau
        Joueur(size_t id, const std::string& nom, Couleur couleur) : 
        id(id), nom(nom), couleur(couleur),score(0),plateau(new Plateau()), main(new Main()){}

        //Destructeur de Joueur : plateau et main également
        ~Joueur() {
        delete plateau;
        delete main;
    }
        // Interdiction de la copie et affectation
        Joueur(const Joueur&) = delete;
        Joueur& operator=(const Joueur&) = delete;

        // Les getteurs
        size_t getId() const { return id; }
        const std::string& getNom() const { return nom; }
        Couleur getCouleur() const { return couleur; }
        int getScore() const { return score; }
        Main& getMain() const { return *main; }
        Plateau& getPlateau() const { return *plateau; }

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
        CarteObjectif * carteObjectifCommun;
        CarteObjectif * carteObjectifSecret;
    public:
        // Constructeur de main : aucune carte à la base, se remplira en début de partie
        Main(): maxCarte(3), nbCarte(0), carteMain(new Carte*[maxCarte]{}),
        carteObjectifCommun(nullptr),carteObjectifSecret(nullptr){}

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
        const CarteObjectif *getCarteObjectifCommun() const{return carteObjectifCommun;}
        const CarteObjectif *getCarteObjectifSecret() const{return carteObjectifSecret;}

        // méthodes
        void ajouter_carte_main(Carte *c );
        void main_depart(Pioche& pioche);
        const Carte* retirer_carte_main(int indice);

        void ajouter_carte_objectif_commun(CarteObjectif *c);
        void ajouter_carte_objectif_secret(CarteObjectif *c);
};