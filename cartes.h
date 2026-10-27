#include <iostream>
#include <string>

using namespace std;

class Carte {
private: 
  unsigned int id;
  bool coin;
public: 
Carte(bool c, unsigned int i) : coin(c) id(i) {};
unsigned int getId const {return id;}
bool getCoin const {return coin;}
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
parchemin}

enum Schema {
pos1,
pos2,
...} //WIP

class CarteObjectif : Public Carte {
private : 
  unsigned int socre;
  Condition TypeCondition;
  std::vector<Ressource> sequenceRes;
  std::vector<Objet> sequenceObj;
  std::vector<schema> schemaCarte;
public : 
