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
  score(s), typeCondition(cond), sequenceRes(cond == ressource ? res : std::vector<Ressource>{}), sequenceObj(cond == objet ? obj : std::vector<Objet>{}), schemaCarte(cond == schema ? sch : std::vector<Schema>{}) {}// on initilisa que la sequence de la condition
  unsigned int getScore() const {return score;}
  Condition getCondition() const {return TypeCondition;}
  std::vector<Ressource> getRessource() const {return sequenceRes;}
  std::vector<Objet> getObjet() const {return sequenceObj;}
  std::vector<schema> getSchema() const {return schemaCarte;}
  unsigned int calculerScore(/*Plateau du joueur qui possède la carte*/) // WIP => quand on aura mis au point la structure d'un plateau  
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
  std::vector<Coin*> coinsRecto;
  std::vector<Coin*> coinsVerso;
  Couleur couleur;
  bool placee;
public : 
  CarteCoins(TypeCarte t, std::vector<Coin*> cr, std::vector<Coin*> cv, Couleur c) : type(t), coinsRecto(cr), coinsVerso(cv), couleur(c), recto(TRUE), placee(FALSE) {}
  TypeCarte getType() const {return type;}
  bool getRecto() const {return recto;}
  std::vector<Coin*> getCoinsRecto() const {return coinsRecto;}
  std::vector<Coin*> getCoinsVerso() const {return coinsVerso;}
  Couleur getCouleur() const {return couleur;}
  bool getPlacee() const {return placee;}
  ~CarteCoins();//WIP => il faut détruire les coins aussi
  void Placer(/*Plateau du joueur qui possède la carte*/) {placee=True; /*Placement de la carte*/ };
  void Retourner() {if(recto==TRUE) {recto=FALSE;} else {recto=TRUE;}}// lors de la manipulation de l'objet, en fonction de l'attribut recto il faudra utiliser soit les coins recto soit les coins verso

};
  

