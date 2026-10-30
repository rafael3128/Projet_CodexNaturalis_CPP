#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;

class Carte {
  private: 
    unsigned int id;
    bool coin;
  public: 
    // constructeur
    Carte(bool c, unsigned int i) : coin(c), id(i) {};
    // destructeur
    ~Carte() = default;
    // impossibilité de copie
    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;

    // getteurs
    unsigned int getId() const {return id;}
    bool getCoin() const {return coin;}
};

enum class Condition {
objet,
ressource,
schema};

enum class Ressource {
insecte,
animal,
plante, 
champignon};

enum class Objet{
plume,
encre,
parchemin};

enum class Schema {
pos1,
pos2,
...}; //WIP

class CarteObjectif : public Carte {
  private : 
    unsigned int score;
    Condition TypeCondition;
    std::vector<Ressource> sequenceRes;
    std::vector<Objet> sequenceObj;
    std::vector<Schema> schemaCarte;
  public :
    // constructeur
    CarteObjectif(bool c, unsigned int i, unsigned int s, Condition cond, std::vector<Ressource> res, std::vector<Objet> obj, std::vector<Schema> sch) 
    : Carte(c, i), score(s), TypeCondition(cond), 
      sequenceRes(cond == Condition::ressource ? res : std::vector<Ressource>()), 
      sequenceObj(cond == Condition::objet ? obj : std::vector<Objet>()), 
      schemaCarte(cond == Condition::schema ? sch : std::vector<Schema>()) {
      if (c!=false) throw /*Classe Exception => carte objectif ne peut pas avoir de coins*/;
      if (s<1) throw  /*Classe Exception => score doit être positif et non nul*/;
      }// on initilise que la sequence de la condition
    // getteurs
    unsigned int getScore() const {return score;}
    Condition getCondition() const {return TypeCondition;}
    std::vector<Ressource> getRessource() const {return sequenceRes;}
    std::vector<Objet> getObjet() const {return sequenceObj;}
    std::vector<Schema> getSchema() const {return schemaCarte;}
    // méthodes
    unsigned int calculerScore(/*Plateau du joueur qui possède la carte*/) {} // WIP => quand on aura mis au point la structure d'un plateau  
 
  // destructeur
    ~CarteObjectif()=default;
 };


enum class Etat{
visible,
cache,
recouvert};

enum class Symbole {
insecte,
animal,
plante, 
champignon,
plume,
encre,
parchemin,
vide};


// pas de destructeur ? => default pour classe carteobjectif , il n'y a pas de d'objet composé par cette classe (à moins que tu parles de coin dans ce cas la c'est cartecoins qui gère)




class Coin { 
  private : 
    unsigned int position;
    Etat etat;
    Symbole symbole;

    Coin(const Coin&) = default;
    Coin& operator=(const Coin&) = default; // privé pcq on pourrait en avoir besoin 
  public : 
    // constructeur
    Coin(unsigned int p, Etat e, Symbole s) 
        : position((p >= 1 && p <= 4) ? p : 1), 
          etat(e), 
          symbole(e != Etat::cache ? s : Symbole) {}
    // getteurs 
    unsigned int getPosition() const {return position;}
    Etat getEtat() const {return etat;}
    Symbole getSymbole() const {return symbole;}
    // méthodes
    void couvrir() {etat=Etat::recouvert;}
    void findepartie() {
        if (etat == Etat::recouvert) { 
            etat = (symbole != Symbole::vide) ? Etat::visible : Etat::cache;
        }
    } //on remet le coin à son état original => si il a été recouvert durant la partie
};

enum class TypeCarte {
ressource,
dorure,
depart};

enum class Couleur {
rouge,
vert,
bleu,
violet,
gris};

class CarteCoins : public Carte {
  private : 
    TypeCarte type;
    bool recto;
    std::array<Coin*,4> coinsRecto;
    std::array<Coin*,4> coinsVerso;
    Couleur couleur;
    bool placee;
    int posx;
    int posy;
  public : 
    // constructeur
    CarteCoins(bool c=true, unsigned int i, TypeCarte t, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co) : Carte(c,i), type(t), coinsRecto(cr), coinsVerso(cv), couleur(co!=Couleur::gris ? co : Couleur), recto(true), placee(false) , posx(0), posy(0) {
      for (int i = 0; i < 4; i++) {
            if(i+1!=coinsRecto[i]->getPosition()) throw /*Classe Exception => la position du coin dans l'array doit correspondre à son attribut position*/;
            if(i+1!=coinsVerso[i]->getPosition()) throw /*Classe Exception => la position du coin dans l'array doit correspondre à son attribut position*/; //=> idem pour le verso
            if(coinsRecto[i]==nullptr) throw /*Classe Exception => pas de coins nuls*/;
            if(coinsVerso[i]==nullptr) throw /*Classe Exception => pas de coins nuls*/;
    }
    // getteurs
    TypeCarte getType() const {return type;}
    bool getRecto() const {return recto;}
    std::array<Coin*,4> getCoinsRecto() const {return coinsRecto;}
    std::array<Coin*,4> getCoinsVerso() const {return coinsVerso;}
    Couleur getCouleur() const {return couleur;}
    bool getPlacee() const {return placee;}
    int getPosx() const {return posx;}
    int getPosy() const {return posy;}
    // destructeur
    ~CarteCoins() {
       for (int i = 0; i < 4; i++) {
            delete coinsRecto[i];
            delete coinsVerso[i];
        }} // on  détruit aussi les coins pointés par la carte
    // méthodes
    /*void Placer(int x, int y, /*Plateau du joueur qui possède la carte*/) {placee=true; posx=x; posy=y;/*Placement de la carte };*/
    void Retourner() {if(recto==true) {recto=false;} else {recto=true;}}// lors de la manipulation de l'objet, en fonction de l'attribut recto il faudra utiliser soit les coins recto soit les coins verso
    void setPlacer() {if(placee==false) {placee=true;}}
    void setPosition(int x, int y) {if(placee==true) posx=x; posy=y; else {throw erreur;}}
  };
  
class CarteRessource : public CarteCoins {
private : 
public : 
  CarteRessource(bool c, unsigned int i, TypeCarte t=TypeCarte::ressource, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co) : CarteCoins(c, i, t, cr, cv, co) {}
  std::vector<Ressource> CompterRessourcesVisible(){};//WIP
};

enum class ConditionScore{
rien,
coin,
plume,
encre,
parchemin};

class CarteDorure : public CarteCoins {
private : 
  unsigned int score;
  std::vector<Ressource> conditionPlacement;
  ConditionScore conditionScore;
public : 
  // constructeur
  CarteDorure(bool c=true, unsigned int i, TypeCarte t=TypeCarte::dorure, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co, unsigned int s, std::vector<Ressource> cp, ConditionScore cs) :  CarteCoins(c, i, t, cr, cv, co),
  conditionPlacement(cp), conditionScore(cs), score(s) {if (s<1) throw  /*Classe Exception => score doit être positif et non nul*/;}
  //getteur
  unsigned int getScore() const {return score;}
  std::vector<Ressource> getConditionPlacement() const {return conditionPlacement;}
  ConditionScore getConditionScore() const {return conditionScore;}
  //méthodes
  unsigned int CalculerScore(/*Plateau du joueur qui possède la carte*/){if(conditionScore==rien) {unsigned int res=score;} else {unsigned int res=0; res= score*(/*Fonction qui compte le nombre de symbole sur le plateau*/(conditionScore));} return res;}
  /*bool VerifierCondition(/*Plateau du joueur qui possède la carte*/) { for (Ressource r : conditionPlacement) {
    if (/*Fonction qui compte le nombre de symbole sur le plateau*/(r)<1) { // Porblème si on a plusiuers fois le même symbole du coup WIP
        return false;} return true;}}
  void Placer(/*Plateau du joueur qui possède la carte*/) {if (this->VerifierCondition(/*Plateau du joueur qui possède la carte*/)==false) {cout<<"La condition n'est pas vérifiée, le placement est impossible";} else {
  this->CarteCoins::Placer(/*Plateau du joueur qui possède la carte*/);}} */
  };


class CarteDepart : public CarteCoins {
  private : 
    std::vector<Symbole> symbolesCentrauxVerso;
  public : 
    CarteDepart(bool c=true, unsigned int i, TypeCarte t=TypeCarte::depart, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co=Couleur::gris, std::vector<Symbole> scv) :  CarteCoins(c, i, t, cr, cv, co), symbolesCentrauxVerso(scv) {}
    std::vector<Symbole> getSymbolesCentrauxVerso() const { return symbolesCentrauxVerso;}
};
  


  // Les constructeurs ne possèdent pas toutes les contraintes => exemple carte de départ a des coins qui ne puevent pas être cachés 
  
