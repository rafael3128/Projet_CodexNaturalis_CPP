#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>
#include <cstddef>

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


enum class CodeSchema {// les formes décrites sont du haut vers le bas => score = 2 pour les diagonales, score = 3 pour les L/J
diagonaleRouge, //trois cartes rouges en diagonale de droite à gauche
diagonaleVert, // trois cartes vertes en diagonale de gauche à droite
diagonaleBleu, //trois cartes bleues en diagonale de droite à gauche
diagonaleViolet,//trois cartes bleues en diagonale de gauche à droite
LRougeVert,//deux cartes rouges alignées verticalement (qui ne se touchent pas) et une carte verte sur le coin bas droit de la deuxième carte rouge (un espèce de L décalé)
JVertViolet, //deux cartes vertes alignées verticalement (qui ne se touchent pas) et une carte violette sur le coin bas gauche de la deuxième carte verte (un espèce de J)
LInvBleuRouge, //deux cartes bleues alignées verticalement (qui ne se touchent pas) et une carte rouge sur le coin haut droit de la première carte bleue (un espèce de L inversé)
JInvVioletBleu}; //deux cartes violettes alignées verticalement (qui ne se touchent pas) et une carte bleue sur le coin haut gauche de la première carte violette (un espèce de J inversé)
//Il y a  8 cartes objectifs de placement qui sont représentées par des codes 

struct PartieSchema {
  int dx;
  int dy;
  Couleur couleur;
};

struct DefinitionSchema {
  std::array<PartieSchema, 3> parties;
};

inline const DefinitionSchema* obtenirDefinitionSchema(CodeSchema schema) {
  static const std::array<DefinitionSchema, 8> definitions = {{
    DefinitionSchema{{PartieSchema{0, 0, Couleur::rouge}, PartieSchema{1, 1, Couleur::rouge}, PartieSchema{2, 2, Couleur::rouge}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::vert}, PartieSchema{-1, 1, Couleur::vert}, PartieSchema{-2, 2, Couleur::vert}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::bleu}, PartieSchema{1, 1, Couleur::bleu}, PartieSchema{2, 2, Couleur::bleu}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::violet}, PartieSchema{-1, 1, Couleur::violet}, PartieSchema{-2, 2, Couleur::violet}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::rouge}, PartieSchema{0, 2, Couleur::rouge}, PartieSchema{1, 3, Couleur::vert}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::vert}, PartieSchema{0, 2, Couleur::vert}, PartieSchema{-1, 3, Couleur::violet}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::bleu}, PartieSchema{0, 2, Couleur::bleu}, PartieSchema{1, 1, Couleur::rouge}}},
    DefinitionSchema{{PartieSchema{0, 0, Couleur::violet}, PartieSchema{0, 2, Couleur::violet}, PartieSchema{-1, 1, Couleur::bleu}}}
  }};

  const std::size_t index = static_cast<std::size_t>(schema);
  return index < definitions.size() ? &definitions[index] : nullptr;
}

//pour les objetcifs des objets => 4 cartes 
// 3pts => une plume, une encre, un parchemin
// 2pts => deux parchemins
// 2pts => deux encres
// 2pts => deux plumes

//pour les objectifs de ressources => 4 cartes 
// 2pts => 3 champignons
// 2pts => 3 plantes
// 2pts => 3 insectes
// 2pts => 3 animaux


class CarteObjectif : public Carte {
  private : 
    unsigned int score;
    Condition TypeCondition;
    std::vector<Ressource> sequenceRes;
    std::vector<Objet> sequenceObj;
    CodeSchema schemaCarte;
  public :
    // constructeur
    CarteObjectif(bool c, unsigned int i, unsigned int s, Condition cond, std::vector<Ressource> res, std::vector<Objet> obj, CodeSchema sch) 
    : Carte(c, i), score(s), TypeCondition(cond), 
      sequenceRes(cond == Condition::ressource ? res : std::vector<Ressource>()), 
      sequenceObj(cond == Condition::objet ? obj : std::vector<Objet>()), 
      schemaCarte(cond == Condition::schema ? sch : CodeSchema()) {
      if (c!=false) throw /*Classe Exception => carte objectif ne peut pas avoir de coins*/;
      if (s<1) throw  /*Classe Exception => score doit être positif et non nul*/;
      }// on initilise que la sequence de la condition
    // getteurs
    unsigned int getScore() const {return score;}
    Condition getCondition() const {return TypeCondition;}
    std::vector<Ressource> getRessource() const {return sequenceRes;}
    std::vector<Objet> getObjet() const {return sequenceObj;}
    CodeSchema getSchema() const {return schemaCarte;}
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
          symbole(s){}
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
    CarteCoins(bool c=true, unsigned int i, TypeCarte t, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co) : Carte(c,i), type(t), coinsRecto(cr), coinsVerso(cv), couleur(co), recto(true), placee(false) , posx(0), posy(0) {
      for (int i = 0; i < 4; i++) {
            if(i+1!=coinsRecto[i]->getPosition()) throw /*Classe Exception => la position du coin dans l'array doit correspondre à son attribut position*/;
            if(i+1!=coinsVerso[i]->getPosition()) throw /*Classe Exception => la position du coin dans l'array doit correspondre à son attribut position*/; //=> idem pour le verso
            if(coinsRecto[i]==nullptr) throw /*Classe Exception => pas de coins nuls*/;
            if(coinsVerso[i]==nullptr) throw /*Classe Exception => pas de coins nuls*/;
    }}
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
        }} // on détruit aussi les coins pointés par la carte
    // méthodes
    void Retourner() {if(recto==true) {recto=false;} else {recto=true;}}// lors de la manipulation de l'objet, en fonction de l'attribut recto il faudra utiliser soit les coins recto soit les coins verso
    void setPlacer() {if(placee==false) {placee=true;}}
    void setPosition(int x, int y) {if(placee==true) {posx=x; posy=y;} else {throw "erreur";};}
      };
  
class CarteRessource : public CarteCoins {
private : 
  unsigned int score; // toutes les cartes ressource n'ont pas forcément de score, mais si il est à 0, lorsque la carte est placée le score du joueur ne changera pas
public : 
  CarteRessource(bool c, unsigned int i, TypeCarte t=TypeCarte::ressource, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co, unsigned int s) : CarteCoins(c, i, t, cr, cv, co), score(s) {}
  unsigned int getScore() const {return score;}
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
  std::unordered_map<Ressource, int> conditionPlacement;
  ConditionScore conditionScore;
public : 
  // constructeur
  CarteDorure(bool c=true, unsigned int i, TypeCarte t=TypeCarte::dorure, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co, unsigned int s, std::unordered_map<Ressource, int> cp, ConditionScore cs) :  CarteCoins(c, i, t, cr, cv, co),
  conditionPlacement(cp), conditionScore(cs), score(s) {if (s<1) throw  /*Classe Exception => score doit être positif et non nul*/;}
  //getteur
  unsigned int getScore() const {return score;}
  std::unordered_map<Ressource, int> getConditionPlacement() const {return conditionPlacement;}
  ConditionScore getConditionScore() const {return conditionScore;}
}; 


class CarteDepart : public CarteCoins {
  private : 
    std::vector<Symbole> symbolesCentrauxVerso;
  public : 
    CarteDepart(bool c=true, unsigned int i, TypeCarte t=TypeCarte::depart, std::array<Coin*,4> cr, std::array<Coin*,4> cv, Couleur co=Couleur::gris, std::vector<Symbole> scv) :  CarteCoins(c, i, t, cr, cv, co), symbolesCentrauxVerso(scv) {}
    std::vector<Symbole> getSymbolesCentrauxVerso() const { return symbolesCentrauxVerso;}
};
  


 