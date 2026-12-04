#ifndef CARTES_H
#define CARTES_H

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <array>
#include <unordered_map>
#include <cstddef>
#include "exception.h"

using namespace std;

enum class Symbole {
insecte,
animal,
plante, 
champignon,
plume,
encre,
parchemin,
vide};

inline std::ostream& operator<<(std::ostream& os, Symbole s) {
    switch (s) {
        case Symbole::insecte: return os << "\033[35mIns\033[0m";
        case Symbole::animal: return os << "\033[34mAni\033[0m";
        case Symbole::plante: return os << "\033[32mPla\033[0m";
        case Symbole::champignon: return os << "\033[31mCha\033[0m";
        case Symbole::plume: return os << "Plu";
        case Symbole::encre: return os << "Enc";
        case Symbole::parchemin: return os << "Par";
        case Symbole::vide: return os <<"   ";
        default:             return os << "XXX";
    }
}

enum class Couleur {
rouge,
vert,
bleu,
violet,
gris};


enum class Ressource {
insecte,
animal,
plante, 
champignon};
inline std::ostream& operator<<(std::ostream& os, Ressource r) {
    switch (r) {
        case Ressource::insecte: return os << "Insecte";
        case Ressource::animal: return os << "Animal";
        case Ressource::plante: return os << "Plante";
        case Ressource::champignon: return os << "Champignon";
        default:             return os << "Inconnu";
    }
}

inline std::string symToStr(Symbole s) {
    std::ostringstream oss;
    oss << s;
    return oss.str();
}

enum class Objet{
plume,
encre,
parchemin};

inline std::ostream& operator<<(std::ostream& os, Objet o) {
    switch (o) {
        case Objet::plume: return os << "Plume";
        case Objet::encre: return os << "Encre";
        case Objet::parchemin: return os << "Parchemin";
        break;
    }
}

enum class TypeCarte {
ressource,
dorure,
depart};

enum class Condition {
objet,
ressource,
schema};

enum class ConditionScore{
rien,
coin,
plume,
encre,
parchemin};

inline std::ostream& operator<<(std::ostream& os, ConditionScore cs) {
    switch (cs) {
        case ConditionScore::rien:      return os; // N'affiche rien
        case ConditionScore::coin:      return os << "/Coin"; // ou "/C"
        case ConditionScore::plume:     return os << "/Plume"; // ou "/P"
        case ConditionScore::encre:     return os << "/Encre"; // ou "/E"
        case ConditionScore::parchemin: return os << "/Parch"; // ou "/Pa"
    }
    return os;
}

enum class Etat{
visible,
cache,
recouvert};



class Carte {
  private: 
    unsigned int id;
    bool coin;
  public: 
    // constructeur
    Carte(bool c, unsigned int i) : id(i),coin(c)  {};
    // destructeur
    virtual ~Carte() = default;
    // impossibilité de copie
    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;

    // getteurs
    unsigned int getId() const {return id;}
    bool getCoin() const {return coin;}
    // methode 
    virtual void afficher(int ligne, std::ostream& f)=0;
};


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
      if (c!=false) throw ExceptionGrave("Une carte objectif ne peut pas avoir de coins");
      if (s<1) throw  ExceptionGrave("Une carte objectif doit avoir un score positif et non nul");
      }// on initilise que la sequence de la condition
    // getteurs
    unsigned int getScore() const {return score;}
    Condition getCondition() const {return TypeCondition;}
    std::vector<Ressource> getRessource() const {return sequenceRes;}
    std::vector<Objet> getObjet() const {return sequenceObj;}
    CodeSchema getSchema() const {return schemaCarte;}
  // destructeur
    ~CarteObjectif()=default;
  // methode
    void afficher(int ligne, std::ostream& f) override {
      if (ligne!=-1) throw ExceptionGrave("Une carte objectif ne peut pas être placée");
      switch (TypeCondition) {
        case Condition::objet:
          f << "Carte Objectif - Score: " << score << ", Condition: Objet, Sequence: ";
          for (const auto& obj : sequenceObj) {
            f << obj << " ";
            }
            f << std::endl;
          break;
        case Condition::ressource:
          f << "Carte Objectif - Score: " << score << ", Condition: Ressource, Sequence: ";
          for (const auto& res : sequenceRes) {
            f << res << " ";
            }
          f << std::endl;
          break;
        case Condition::schema:
          f << "Carte Objectif - Score: " << score << ", Condition: Schema, Code:";
          switch (schemaCarte) {
            case CodeSchema::diagonaleRouge:
              f << " Diagonale Rouge";
              break;
            case CodeSchema::diagonaleVert:
              f  << " Diagonale Vert";
              break;
            case CodeSchema::diagonaleBleu:
              f << " Diagonale Bleu";
              break;
            case CodeSchema::diagonaleViolet:
              f << " Diagonale Violet";
              break;
            case CodeSchema::LRougeVert:
              f << " L Rouge Vert";
              break;
            case CodeSchema::JVertViolet:
              f << " J Vert Violet";
              break;
            case CodeSchema::LInvBleuRouge:
              f << " L Inverse Bleu Rouge";
              break;
            case CodeSchema::JInvVioletBleu:
              f << " J Inverse Violet Bleu";
              break;
          }
          f << std::endl;
          break;
      }
    }
 };


class Coin { 
  private : 
    unsigned int position;
    Etat etat;
    Symbole symbole;
  public : 
  Coin(const Coin&) = default;
    Coin& operator=(const Coin&) = default; 
    // constructeur
    Coin(unsigned int p, Etat e, Symbole s) 
        : position(p), 
          etat(e), 
          symbole(s){
            if (p < 1 || p > 4) throw ExceptionGrave("Le rang du coin doit être comprise entre 1 et 4");
          }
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

class CarteCoins : public Carte {
  private : 
    TypeCarte type;
    bool recto;
    std::array<Coin,4> coinsRecto;
    std::array<Coin,4> coinsVerso;
    Couleur couleur;
    bool placee;
    int posx;
    int posy;
  public : 
    // constructeur
    CarteCoins(unsigned int i, TypeCarte t, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, Couleur co, bool c=true) : Carte(c,i), type(t), coinsRecto(cr), coinsVerso(cv), couleur(co), recto(true), placee(false) , posx(0), posy(0) {
      for (unsigned int j = 0; j < 4; j++) {
            if(j+1!=coinsRecto[j].getPosition()) throw ExceptionGrave("La position du coin dans l'array doit correspondre à son attribut position"); 
            if(j+1!=coinsVerso[j].getPosition()) throw ExceptionGrave("La position du coin dans l'array doit correspondre à son attribut position"); 
    }}
    // getteurs
    TypeCarte getType() const {return type;}
    bool getRecto() const {return recto;}
    std::array<Coin, 4>& getCoinsRecto() { return coinsRecto; }
    std::array<Coin, 4>& getCoinsVerso() { return coinsVerso; }
    const std::array<Coin, 4>& getCoinsRecto() const { return coinsRecto; }
    const std::array<Coin, 4>& getCoinsVerso() const { return coinsVerso; }
    Couleur getCouleur() const {return couleur;}
    bool getPlacee() const {return placee;}
    int getPosx() const {return posx;}
    int getPosy() const {return posy;}
    // destructeur
    ~CarteCoins()= default;
    // méthodes
    void Retourner() {if(recto==true) {recto=false;} else {recto=true;}}// lors de la manipulation de l'objet, en fonction de l'attribut recto il faudra utiliser soit les coins recto soit les coins verso
    void setPlacer() {if(placee==false) {placee=true;}}
    void setPosition(int x, int y) {if(placee==true) {posx=x; posy=y;} else {throw ExceptionGrave("La carte n'est pas placée sur le plateau");};}
      };
  

class CarteRessource : public CarteCoins {
private : 
  unsigned int score; // toutes les cartes ressource n'ont pas forcément de score, mais si il est à 0, lorsque la carte est placée le score du joueur ne changera pas
public : 
  CarteRessource(unsigned int i, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, Couleur co, unsigned int s, bool c=true, TypeCarte t=TypeCarte::ressource) : CarteCoins(i, t, cr, cv, co,c), score(s) {}
  unsigned int getScore() const {return score;}
  // methode 
  Symbole getRessourceCentrale() const {
        switch (getCouleur()) {
            case Couleur::violet:
                return Symbole::insecte;
                break;
            case Couleur::bleu:
                return Symbole::animal;
                break;
            case Couleur::vert:
                return Symbole::plante;
                break;
            case Couleur::rouge:
                return Symbole::champignon;
                break; 
        }
    }
  void afficher(int ligne, std::ostream& f) override {
    if (ligne<0 || ligne>2) throw ExceptionGrave("La ligne doit être entre 0 et 2");
    std::array<std::array<std::string, 3>, 3> carte;
    if (getRecto()==true) {
      carte = {{
          
          {"[" + symToStr(getCoinsRecto()[0].getSymbole()) + "]", "---", "[" + symToStr(getCoinsRecto()[1].getSymbole()) + "]"},
          {"|", std::to_string(getScore()), "|"},
          {"[" + symToStr(getCoinsRecto()[2].getSymbole()) + "]", "---", "[" + symToStr(getCoinsRecto()[3].getSymbole()) + "]"}
          }};}
    else {
      carte = {{
          {"[" + symToStr(getCoinsVerso()[0].getSymbole()) + "]", "---", "[" + symToStr(getCoinsVerso()[1].getSymbole()) + "]"},
          {"|", symToStr(getRessourceCentrale()), "|"},
          {"[" + symToStr(getCoinsVerso()[2].getSymbole()) + "]", "---", "[" + symToStr(getCoinsVerso()[3].getSymbole()) + "]"}
          }};;}
      switch(getCouleur()) {
        case Couleur::rouge:
          f << "\033[31m";
          
          for (const auto& row : carte[ligne]) {
                  f << row;
              }
          f<<"\033[0m";
          break;
        case Couleur::vert:
          f << "\033[32m";
          for (const auto& row : carte[ligne]) {
                  f << row;

          }
          f<<"\033[0m";
          break;
        case Couleur::bleu:
          f << "\033[34m";
           for (const auto& row : carte[ligne]) {
                  f << row;
          }
          f<<"\033[0m";
          break;
        case Couleur::violet:
          f << "\033[35m";
          for (const auto& cellulle : carte[ligne]) {
            f << cellulle;
          }
          f << "\033[0m";
          break;
          
      }};
};



class CarteDorure : public CarteCoins {
private : 
  unsigned int score;
  std::unordered_map<Ressource, int> conditionPlacement;
  ConditionScore conditionScore;
public : 
  // constructeur
  CarteDorure(unsigned int i, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, Couleur co, unsigned int s, std::unordered_map<Ressource, int> cp, ConditionScore cs, bool c=true, TypeCarte t=TypeCarte::dorure) :  CarteCoins(i, t, cr, cv, co, c),
  conditionPlacement(cp), conditionScore(cs), score(s) {if (s<1) throw  ExceptionGrave("Le score doit être positif et non nul");}
  //getteur
  unsigned int getScore() const {return score;}
  std::unordered_map<Ressource, int> getConditionPlacement() const {return conditionPlacement;}
  ConditionScore getConditionScore() const {return conditionScore;}
    void afficher(int ligne, std::ostream& f) override {
    if (ligne<0 || ligne>2) throw ExceptionGrave("La ligne doit être entre 0 et 2");
    std::array<std::array<std::string, 3>, 3> carte;
    if (getRecto()==true) {
       std::ostringstream centre;
      
        if (score > 0) {
            centre << score << conditionScore;
        }

        for (const auto& [ressource, quantite] : conditionPlacement) {
            centre << " " << quantite << ressource;
        }

      carte = {{
          
          {"[" + symToStr(getCoinsRecto()[0].getSymbole()) + "]", "---", "[" + symToStr(getCoinsRecto()[1].getSymbole()) + "]"},
          {"|", centre.str(), "|"},
          {"[" + symToStr(getCoinsRecto()[2].getSymbole()) + "]", "---", "[" + symToStr(getCoinsRecto()[3].getSymbole()) + "]"}
          }};}
    else {
      carte = {{
          {"[" + symToStr(getCoinsVerso()[0].getSymbole()) + "]", "---", "[" + symToStr(getCoinsVerso()[1].getSymbole()) + "]"},
          {"|", "   ", "|"},
          {"[" + symToStr(getCoinsVerso()[2].getSymbole()) + "]", "---", "[" + symToStr(getCoinsVerso()[3].getSymbole()) + "]"}
          }};;}
      switch(getCouleur()) {
        case Couleur::rouge:
          f << "\033[31m";
          
          for (const auto& row : carte[ligne]) {
                  f << row;
              }
          f<<"\033[0m";
          break;
        case Couleur::vert:
          f << "\033[32m";
          for (const auto& row : carte[ligne]) {
                  f << row;

          }
          f<<"\033[0m";
          break;
        case Couleur::bleu:
          f << "\033[34m";
           for (const auto& row : carte[ligne]) {
                  f << row;
          }
          f<<"\033[0m";
          break;
        case Couleur::violet:
          f << "\033[35m";
          for (const auto& cellulle : carte[ligne]) {
            f << cellulle;
          }
          f << "\033[0m";
          break;
          
      }};
};


class CarteDepart : public CarteCoins {
  private : 
    std::array<Symbole, 3> symbolesCentrauxVerso;
  public : 
    CarteDepart(unsigned int i, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, const std::array<Symbole, 3>& scv, bool c=true, TypeCarte t=TypeCarte::depart, Couleur co=Couleur::gris) :  CarteCoins(i, t, cr, cv, co, c), symbolesCentrauxVerso(scv) {
      if (scv.size() != 3) throw ExceptionGrave("Une carte départ doit avoir exactement trois symboles centraux");
    }
    std::array<Symbole, 3> getSymbolesCentrauxVerso() const { return symbolesCentrauxVerso;}
    void afficher(int ligne, std::ostream& f) override { if (ligne<0 || ligne>2) throw ExceptionGrave("La ligne doit être entre 0 et 2");
        std::array<std::array<std::string, 3>, 3> carte;
    if (getRecto()==true) {
       carte  = {{
          
          {"[" + symToStr(getCoinsRecto()[0].getSymbole()) + "]", "---", "[" + symToStr(getCoinsRecto()[1].getSymbole()) + "]"},
          {"|", "   ", "|"},
          {"[" + symToStr(getCoinsRecto()[2].getSymbole()) + "]", "---", "[" + symToStr(getCoinsRecto()[3].getSymbole()) + "]"}
          }};}
    else {
      carte = {{
          {"[" + symToStr(getCoinsVerso()[0].getSymbole()) + "]", "---", "[" + symToStr(getCoinsVerso()[1].getSymbole()) + "]"},
          {"|", " " + symToStr(symbolesCentrauxVerso[0]) +  symToStr(symbolesCentrauxVerso[1])+" "+symToStr(symbolesCentrauxVerso[2])+" ", "|"},
          {"[" + symToStr(getCoinsVerso()[2].getSymbole()) + "]", "---", "[" + symToStr(getCoinsVerso()[3].getSymbole()) + "]"}
          }};;}
          
          for (const auto& row : carte[ligne]) {
                  f << row;
              };

  };
};


#endif