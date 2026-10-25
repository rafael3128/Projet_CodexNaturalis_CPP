// ---------------- Classe joueur------------------
#include<string>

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


        Joueur(size_t id, std::string& nom, Couleur& couleur) : id(id), nom(nom), couleur(couleur){
            score = 0;
        }

        const size_t getId() const{return id;}
        const std::string& getNom() const{return nom;}
        const Couleur& getCouleur() const {return couleur;}
        const int getScore() const {return score;}





};