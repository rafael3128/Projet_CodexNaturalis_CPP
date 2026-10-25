#pragma once
#include<string>
//#include<> la plateau

// ---------------- Classe joueur------------------

class Plateau;
class Main;

enum Couleur {
    ROUGE,   // Par défaut = 0
    VERT,     // Par défaut = 1
    BLEU,     // Par défaut = 2
    JAUNE,    // Par défaut = 3 
    VIOLET    // Par défaut = 4
};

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
        Joueur(size_t id, const std::string& nom, Couleur& couleur) : 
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






};