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

enum class Symbole {// Les symboles = ressources + objets
insecte,
animal,
plante, 
champignon,
plume,
encre,
parchemin,
vide};

inline std::ostream& operator<<(std::ostream& os, Symbole s) {// Affichage des symboles avec des couleurs ANSI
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


enum class Couleur {// Les couleurs des cartes
rouge,
vert,
bleu,
violet,
gris};

inline const std::string DefinirCouleurTexte(Couleur c) {// Définition des couleurs ANSI pour l'affichage du texte
    switch (c) {
        case Couleur::rouge: return "\033[31m";
        case Couleur::vert: return "\033[32m";
        case Couleur::bleu: return "\033[34m";
        case Couleur::violet: return "\033[35m";
        case Couleur::gris: return "\033[0m";
        default: return "\033[0m"; // Réinitialisation de la couleur
    }
};


enum class Ressource {// Les ressources sont des symboles spécifiques
insecte,
animal,
plante, 
champignon};
inline std::ostream& operator<<(std::ostream& os, Ressource r) {// Affichage des ressources pour les cartes objectif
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


enum class Objet{// Les objets sont des symboles spécifiques
plume,
encre,
parchemin};

inline std::ostream& operator<<(std::ostream& os, Objet o) {// Affichage des objets pour les cartes objectif
    switch (o) {
        case Objet::plume: return os << "Plume";
        case Objet::encre: return os << "Encre";
        case Objet::parchemin: return os << "Parchemin";
        break;
    }
}


enum class TypeCarte {// Les types de cartes
ressource,
dorure,
depart};

inline std::ostream& operator<<(std::ostream& os, TypeCarte t) {// Affichage des types de cartes pour la main
    switch (t) {
        case TypeCarte::ressource: return os << "Ressource";
        case TypeCarte::dorure: return os << "Dorure";
        case TypeCarte::depart: return os << "Départ";
    }
    return os;
}


enum class Condition {// Les conditions pour les cartes objectif
objet,
ressource,
schema};


enum class ConditionScore{//Condition des cartes dorures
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



class Carte {// Classe abstraite représentant une carte
  private: 
    unsigned int id;// identifiant unique de la carte
    bool coin;// indique si la carte possède des coins ou non
  protected:
    // constructeur protégé (classe abstraite)
    Carte(bool c, unsigned int i) : id(i), coin(c) {}
  public: 
    // destructeur
    virtual ~Carte() = default;
    // impossibilité de copie
    Carte(const Carte&) = delete;
    Carte& operator=(const Carte&) = delete;
    // getteurs
    unsigned int getId() const {return id;}
    bool getCoin() const {return coin;}
    // methode 
    virtual void afficher(int ligne, std::ostream& f)=0;//virtuel 
};

//Définition du schema pour les cartes objectif de placement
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

class CarteFactory;

class CarteObjectif : public Carte {// Classe représentant une carte objectif
  private : 
    unsigned int score; // score de la carte objectif
    Condition TypeCondition;// condition de la carte objectif
    std::vector<Ressource> sequenceRes;
    std::vector<Objet> sequenceObj;
    CodeSchema schemaCarte;

    // constructeur privé : seule CarteFactory peut instancier les cartes officielles
    CarteObjectif(bool c, unsigned int i, unsigned int s, Condition cond, std::vector<Ressource> res, std::vector<Objet> obj, CodeSchema sch) : Carte(c, i), score(s), TypeCondition(cond), 
      sequenceRes(cond == Condition::ressource ? res : std::vector<Ressource>()), 
      sequenceObj(cond == Condition::objet ? obj : std::vector<Objet>()), 
      schemaCarte(cond == Condition::schema ? sch : CodeSchema()) {
      if (c!=false) throw ExceptionGrave("Une carte objectif ne peut pas avoir de coins");
      if (s<1) throw  ExceptionGrave("Une carte objectif doit avoir un score positif et non nul");
      }// on initilise que la sequence de la condition
    friend class CarteFactory;
  public :
    // getteurs
    unsigned int getScore() const {return score;}
    Condition getCondition() const {return TypeCondition;}
    std::vector<Ressource> getRessource() const {return sequenceRes;}
    std::vector<Objet> getObjet() const {return sequenceObj;}
    CodeSchema getSchema() const {return schemaCarte;}
  // destructeur
    ~CarteObjectif()=default;
  // methode
    void afficher(int ligne, std::ostream& f) override { //affichage de la carte objectif dans le terminal => ligne puisqu'elle n'a pas de coins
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


class Coin { // Classe représentant un coin sur la carte
  private : 
    unsigned int position;// rang du coin sur la carte (1 à 4)
    Etat etat;// état du coin (visible, caché ou recouvert)
    Symbole symbole;// symbole du coin (insecte, animal, plante, champignon, plume, encre, parchemin ou vide)
  public : 
    // constructeur
    Coin(unsigned int p, Etat e, Symbole s) 
        : position(p), 
          etat(e), 
          symbole(s){
            if (p < 1 || p > 4) throw ExceptionGrave("Le rang du coin doit être comprise entre 1 et 4");
          }
    Coin(const Coin&) = default;// constructeur de copie
    Coin& operator=(const Coin&) = default;// opérateur d'affectation 
    // getteurs 
    unsigned int getPosition() const {return position;}
    Etat getEtat() const {return etat;}
    Symbole getSymbole() const {return symbole;}
    // méthodes
    void couvrir() {etat=Etat::recouvert;} // on recouvre le coin quand une carte est placée dessus
    void findepartie() {// on remet le coin à son état original => si il a été recouvert durant la partie
        if (etat == Etat::recouvert) { 
            etat = (symbole != Symbole::vide) ? Etat::visible : Etat::cache;
        }
    }
};


class CarteCoins : public Carte {// Classe abstraite représentant une carte avec des coins
  private : 
    TypeCarte type;// type de la carte (ressource, dorure ou départ)
    bool recto;// indique si la carte est affichée/placée sur son recto ou verso
    std::array<Coin,4> coinsRecto;// coins du recto de la carte
    std::array<Coin,4> coinsVerso;// coins du verso de la carte
    Couleur couleur;// couleur de la carte
    bool placee;// indique si la carte est placée sur la table
    int posx;// position x de la carte
    int posy;// position y de la carte
  protected:
    std::string coinToStr(const Coin& c) const {// méthode pour afficher un coin en fonction de son état
        if (c.getEtat() == Etat::cache) return "     "; // 5 espaces (même largeur que "[Ins]")
        return "[" + symToStr(c.getSymbole()) + DefinirCouleurTexte(getCouleur()) + "]";
    }

      Symbole getRessourceCentrale() const {// méthode pour obtenir la ressource centrale de la carte en fonction de sa couleur
        switch (getCouleur()) {
            case Couleur::violet:
              return Symbole::insecte;       
            case Couleur::bleu:
              return Symbole::animal;              
            case Couleur::vert:
              return Symbole::plante;               
            case Couleur::rouge:
              return Symbole::champignon;
            default :  
              return Symbole::vide;               
        }
      };
    // constructeur protégé (classe abstraite)
    CarteCoins(unsigned int i, TypeCarte t, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, Couleur co, bool c=true)
        : Carte(c,i), type(t), recto(true), coinsRecto(cr), coinsVerso(cv), couleur(co), placee(false), posx(0), posy(0) {
      for (unsigned int j = 0; j < 4; j++) {
            if(j+1!=coinsRecto[j].getPosition()) throw ExceptionGrave("La position du coin dans l'array doit correspondre à son attribut position"); 
            if(j+1!=coinsVerso[j].getPosition()) throw ExceptionGrave("La position du coin dans l'array doit correspondre à son attribut position"); 
    }}
  public :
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
    void setPlacer() {if(placee==false) {placee=true;}}//maj de l'attribut placee lorsqu'une carte est placée sur le plateau
    void setPosition(int x, int y) {if(placee==true) {posx=x; posy=y;} else {throw ExceptionGrave("La carte n'est pas placée sur le plateau");};}//maj de l'attribut position lorsqu'une carte est placée sur le plateau
      };
  

class CarteRessource : public CarteCoins {// Classe représentant une carte ressource
private : 
  unsigned int score; // toutes les cartes ressource n'ont pas forcément de score, mais si il est à 0, lorsque la carte est placée le score du joueur ne changera pas
  CarteRessource(unsigned int i, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, Couleur co, unsigned int s, bool c=true, TypeCarte t=TypeCarte::ressource) : CarteCoins(i, t, cr, cv, co,c), score(s) {}
  friend class CarteFactory;
public :
  unsigned int getScore() const {return score;}
  // methodes
  void afficher(int ligne, std::ostream& f) override {//affichage de la carte ressource dans le terminal => en fonction de la ligne et un flux de sortie
    if (ligne<0 || ligne>2) throw ExceptionGrave("La ligne doit être entre 0 et 2");
    std::array<std::array<std::string, 3>, 3> carte;
    if (getRecto()==true) {
      carte = {{
          {coinToStr(getCoinsRecto()[0]), "---",coinToStr(getCoinsRecto()[1])},
          {"|    ",std::to_string(getScore()) +"  ", "    |"},
          {coinToStr(getCoinsRecto()[2]), "---",coinToStr(getCoinsRecto()[3])}
          }};}
    else {
      carte = {{
          {coinToStr(getCoinsVerso()[0]), "---",coinToStr(getCoinsVerso()[1])},
          {"|    ", symToStr(getRessourceCentrale()) + DefinirCouleurTexte(getCouleur()) + "", "    |"},
          {coinToStr(getCoinsVerso()[2]), "---", coinToStr(getCoinsVerso()[3])}
          }};;}
    f << DefinirCouleurTexte(getCouleur());
    for (const auto& row : carte[ligne]) {
                  f << row;
              };
    f << "\033[0m"; // Réinitialisation de la couleur
  }   
};


class CarteDorure : public CarteCoins {// Classe représentant une carte dorure
private : 
  unsigned int score;
  std::unordered_map<Ressource, int> conditionPlacement;// condition de placement de la carte dorure (ex : 2 insectes et 1 plante)
  ConditionScore conditionScore;// condition de score de la carte dorure (si elle en a)
  CarteDorure(unsigned int i, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, Couleur co, unsigned int s, std::unordered_map<Ressource, int> cp, ConditionScore cs, bool c=true, TypeCarte t=TypeCarte::dorure) :  CarteCoins(i, t, cr, cv, co, c),
  score(s), conditionPlacement(cp), conditionScore(cs) {if (s<1) throw  ExceptionGrave("Le score doit être positif et non nul");}
  friend class CarteFactory;
public :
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
            centre << score << "[" << conditionScore << "]";
        }
        for (const auto& [ressource, quantite] : conditionPlacement) {
            centre << " " << quantite << ressource;
        }
      carte = {{
          {coinToStr(getCoinsRecto()[0]), "---", coinToStr(getCoinsRecto()[1])},
          {"|   ", centre.str() +DefinirCouleurTexte(getCouleur()), "   |"},
          {coinToStr(getCoinsRecto()[2]), "---", coinToStr(getCoinsRecto()[3])}
          }};
        }
    else {
      carte = {{
          {coinToStr(getCoinsVerso()[0]), "---", coinToStr(getCoinsVerso()[1])},
          {"|   ", symToStr(getRessourceCentrale()) +DefinirCouleurTexte(getCouleur()), "   |"},
          {coinToStr(getCoinsVerso()[2]), "---", coinToStr(getCoinsVerso()[3])}
          }};
        }
    f << DefinirCouleurTexte(getCouleur());
    for (const auto& row : carte[ligne]) {
      f << row;
    };
    f << "\033[0m"; // Réinitialisation de la couleur
  };
};


class CarteDepart : public CarteCoins {// Classe représentant une carte départ
  private : 
    std::array<Symbole, 3> symbolesCentrauxVerso;// symboles centraux du verso de la carte départ (ils ne dépendent pas de la couleur de la carte)
    CarteDepart(unsigned int i, const std::array<Coin,4>& cr, const std::array<Coin,4>& cv, const std::array<Symbole, 3>& scv, bool c=true, TypeCarte t=TypeCarte::depart, Couleur co=Couleur::gris) :  CarteCoins(i, t, cr, cv, co, c), symbolesCentrauxVerso(scv) {
      if (scv.size() != 3) throw ExceptionGrave("Une carte départ doit avoir exactement trois symboles centraux");
    }
    friend class CarteFactory;
  public :
    std::array<Symbole, 3> getSymbolesCentrauxVerso() const { return symbolesCentrauxVerso;}
    void afficher(int ligne, std::ostream& f) override { if (ligne<0 || ligne>2) throw ExceptionGrave("La ligne doit être entre 0 et 2");
        std::array<std::array<std::string, 3>, 3> carte;
    if (getRecto()==true) {
       carte  = {{
          {coinToStr(getCoinsRecto()[0]), "---", coinToStr(getCoinsRecto()[1])},
          {"|", "           ", "|"},
          {coinToStr(getCoinsRecto()[2]), "---", coinToStr(getCoinsRecto()[3])}
          }};
        }
    else {
      carte = {{
          {coinToStr(getCoinsVerso()[0]), "---", coinToStr(getCoinsVerso()[1])},
          {"| ", "" + symToStr(symbolesCentrauxVerso[0]) +  symToStr(symbolesCentrauxVerso[1])+symToStr(symbolesCentrauxVerso[2])+"", " |"},
          {coinToStr(getCoinsVerso()[2]), "---", coinToStr(getCoinsVerso()[3])}
          }};
        }
          for (const auto& row : carte[ligne]) {
                  f << row;  
              };
              f<<"\033[0m";

  };
};

// Patron de fonction utilitaire pour libérer un vecteur de pointeurs alloués dynamiquement
template <typename T>
void libererVecteur(std::vector<T*>& vec) {
    for (T* elem : vec) {
        delete elem;
    }
    vec.clear();
}

// Design Pattern Factory : seule fabrique autorisée à instancier les 102 cartes officielles
class CarteFactory {
public:
    CarteFactory() = delete;
    CarteFactory(const CarteFactory&) = delete;
    CarteFactory& operator=(const CarteFactory&) = delete;

    static std::vector<CarteObjectif*> creerObjectifs();
    static std::vector<CarteDepart*> creerDeparts();
    static std::vector<CarteRessource*> creerRessources();
    static std::vector<CarteDorure*> creerDorures();
};

#endif