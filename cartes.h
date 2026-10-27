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
  score(s), typeCondition(cond), sequenceRes(cond == ressource ? res : std::vector<Ressource>{}), sequenceObj(cond == objet ? obj : std::vector<Objet>{}), schemaCarte(cond == schema ? sch : std::vector<Schema>{}) {}
  unsigned int getScore() const {return score;}
  Condition getCondition() const {return TypeCondition;}
  std::vector<Ressource> getRessource() const {return sequenceRes;}
  std::vector<Objet> getObjet() const {return sequenceObj;}
  std::vector<schema> getSchema() const {return schemaCarte;}
  unsigned int calculerScore(/*Plateau du joueur qui possède la carte*/) // WIP => quand on aura mis au point la structure d'un plateau

  
};

