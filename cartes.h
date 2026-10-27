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

enum Symbole {
insecte,
animal,
plante, 
champignon};


class CarteObjectif : Public Carte {
private : 
  unsigned int socre;
  Condition TypeCondition;
  sequenceRes : resource[3]
  sequenceObj : objet[2..3]
  schémaCarte : ???
