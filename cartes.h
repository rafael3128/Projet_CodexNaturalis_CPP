#include <iostream>
#include <string>

using namespace std;

class Carte {
private: 
  unsigned int id;
  bool coin;
public: 
Carte(bool c, unsigned int i) : coin(c) id(i) {};
unsigned int getId() const {return id;}
bool getCoin() const {return coin;}
~Carte = default;
Carte(const Carte&) = delete;
Carte& operator=(const Carte&) = delete;
};

enum Condition {
objet,
ressource,
schema};

enum Ressource {
insecte,
animal,
plante, 
champignon};

enum Objet{
plume,
encre,
parchemin};

enum Schema {
pos1,
pos2,
...}; //WIP

class CarteObjectif : public Carte {
private : 
  unsigned int score;
  Condition TypeCondition;
  std::vector<Ressource> sequenceRes;
  std::vector<Objet> sequenceObj;
  std::vector<schema> schemaCarte;
public :
  CarteObjectif(bool c, unsigned int i, unsigned int s, Condition cond, std::vector<Ressource> res, std::vector<Objet> obj, std::vector<Schema> sch) : Carte(c, i),
  score(s), typeCondition(cond), sequenceRes(cond == ressource ? res), sequenceObj(cond == objet ? obj), schemaCarte(cond == schema ? sch) {}// on initilisa que la sequence de la condition
  unsigned int getScore() const {return score;}
  Condition getCondition() const {return TypeCondition;}
  std::vector<Ressource> getRessource() const {return sequenceRes;}
  std::vector<Objet> getObjet() const {return sequenceObj;}
  std::vector<schema> getSchema() const {return schemaCarte;}
  unsigned int calculerScore(/*Plateau du joueur qui possède la carte*/) {} // WIP => quand on aura mis au point la structure d'un plateau  
};

enum Etat{
visible,
cache,
recouvert};

enum Symbole {
insecte,
animal,
plante, 
champignon,
plume,
encre,
parchemin,
vide};


class Coin {
private : 
  unsigned int position;
  Etat etat;
  Symbole symbole;
  const Carte& carte; // carte auquel le coin appartient
  Coin(const Coin&) = default;
  Coin& operator=(const Coin&) = default; // privé pcq on pourrait en avoir besoin 
public : 
  Coin(unsigned int p, Etat e, Symbole s, const Carte& c) : position(p<=4 || p>=1 ? p), etat(e), symbole(e!=cache ? s), carte(c) {}
  unsigned int getPosition() const {return position;}
  Etat getEtat() const {return etat;}
  Symbole getSymbole() const {return symbole;}
  Carte& getCarte() const {return carte;}
  void couvrir() {etat=recouvert;}
  void findepartie() {if (etat==recouvert) { if(symbole!=NULL) {etat=visible;}  else { etat = cache;}}} //on remet le coin à son état original => si il a été recouvert durant la partie
};

enum TypeCarte {
ressource,
dorure,
depart};

enum Couleur {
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
  CarteCoins(bool c=TRUE, unsigned int i, TypeCarte t, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co) : Carte(c,i), type(t), coinsRecto(cr), coinsVerso(cv), couleur(co), recto(TRUE), placee(FALSE) , posx(NULL), posy(NULL) {}
  TypeCarte getType() const {return type;}
  bool getRecto() const {return recto;}
  std::array<Coin*,4> getCoinsRecto() const {return coinsRecto;}
  std::array<Coin*,4> getCoinsVerso() const {return coinsVerso;}
  Couleur getCouleur() const {return couleur;}
  bool getPlacee() const {return placee;}
  int getPosx() const {return posx;}
  int getPosy() const {return posy;}
  ~CarteCoins() {};//WIP => il faut détruire les coins aussi
  void Placer(int x, int y, /*Plateau du joueur qui possède la carte*/) {placee=True; posx=x; posy=y;/*Placement de la carte*/ };
  void Retourner() {if(recto==TRUE) {recto=FALSE;} else {recto=TRUE;}}// lors de la manipulation de l'objet, en fonction de l'attribut recto il faudra utiliser soit les coins recto soit les coins verso
  };
  
class CarteRessource : public CarteCoins {
private : 
public : 
  CarteResource(bool c, unsigned int i, TypeCarte t=ressource, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co) : CarteCoins(c, i, t, cr, cv, co) {}
  std::vector<Ressource> CompterRessourcesVisible();//WIP{};
};

enum ConditionScore{
rien,
coin,
plume,
encre,
parchemin}

class CarteDorure : public CarteCoins {
private : 
  unsigned int score;
  std::vector<Ressource> conditionPlacement;
  ConditionScore conditionScore;
public : 
  CarteDorure(bool c=TRUE, unsigned int i, TypeCarte t=dorure, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co, unsigned int s, std::vector<Ressource> cp, ConditionScore cs) :  CarteCoins(c, i, t, cr, cv, co),
  conditionPlacement(cp), conditionScore(cs) {}
  unsigned int getScore() const {return score;}
  std::vector<Ressource> getConditionPlacement() const {return conditionPlacement;}
  ConditionScore getConditionScore() const {return conditionScore;}
  unsigned int CalculerScore(/*Plateau du joueur qui possède la carte*/){if(conditionScore==rien) {unsigned int res=score;} else {unsigned int res=0; res= score*(/*Fonction qui compte le nombre de symbole sur le plateau*/(conditionScore));} return res;}
  bool VerifierCondition(/*Plateau du joueur qui possède la carte*/) { for (Ressource r : conditionPlacement) {
    if (/*Fonction qui compte le nombre de symbole sur le plateau*/(r)<1) { // Porblème si on a plusiuers fois le même symbole du coup WIP
        return FALSE;} return TRUE;}}
  void Placer(/*Plateau du joueur qui possède la carte*/) {if (this.VerifierCondition(/*Plateau du joueur qui possède la carte*/)==FALSE) {cout<<"La condition n'est pas vérifiée, le placement est impossible";} else {
  this.CarteCoins::Placer(/*Plateau du joueur qui possède la carte*/);}}
  };


class CarteDepart : public CarteCoins {
private : 
  std::vector<Symbole> symbolesCentrauxVerso;
public : 
  CarteDepart(bool c=TRUE, unsigned int i, TypeCarte t=depart, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co=gris, std::vector<Symbole> scv) :  CarteCoins(c, i, t, cr, cv, co), symbolesCentrauxVerso(scv) {}
  std::vector<Symbole> getSymbolesCentrauxVerso() const { return symbolesCentrauxVerso;}
};
  


  // Les constructeurs ne possèdent pas toutes les contraintes => exemple carte de départ a des coins qui ne puevent pas être cachés , les destructeurs aussi 
  
