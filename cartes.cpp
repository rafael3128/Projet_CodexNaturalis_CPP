#include "cartes.h"

void CarteObjectif::afficher(int ligne, std::ostream& f) const { //affichage de la carte objectif dans le terminal => ligne puisqu'elle n'a pas de coins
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
    };

std::string CarteCoins::coinToStr(const Coin& c) const {// méthode pour afficher un coin en fonction de son état
        if (c.getEtat() == Etat::cache) return "     "; // 5 espaces (même largeur que "[Ins]")
        return "[" + symToStr(c.getSymbole()) + DefinirCouleurTexte(getCouleur()) + "]";
    }

Symbole CarteCoins::getRessourceCentrale() const {// méthode pour obtenir la ressource centrale de la carte en fonction de sa couleur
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

void CarteCoins::afficher(int ligne, std::ostream& f) const {
      if (ligne < 0 || ligne > 2) {
        throw ExceptionGrave("La ligne doit être entre 0 et 2");
      }
      const std::array<Coin, 4>& coins = getRecto() ? getCoinsRecto() : getCoinsVerso();
      std::array<std::string, 3> ligneAffichee;
      switch (ligne) {
        case 0:
          ligneAffichee = {coinToStr(coins[0]), "---", coinToStr(coins[1])};
          break;
        case 1:
          ligneAffichee = getLigneCentrale();
          break;
        case 2:
          ligneAffichee = {coinToStr(coins[2]), "---", coinToStr(coins[3])};
          break;
      }

      f << DefinirCouleurTexte(getCouleur());
      for (const auto& cellule : ligneAffichee) {
        f << cellule;
      }
      f << "\033[0m";
    }

std::array<std::string, 3> CarteDorure::getLigneCentrale() const{
    if (getRecto()) {
      std::ostringstream centre;
      if (score > 0) {
        centre << score << "[" << conditionScore << "]";
      }
      for (const auto& [ressource, quantite] : conditionPlacement) {
        centre << " " << quantite << ressource;
      }
      return {"|   ", centre.str() + DefinirCouleurTexte(getCouleur()), "   |"};
    }
    return {"|   ", symToStr(getRessourceCentrale()) + DefinirCouleurTexte(getCouleur()), "   |"};
  }
std::array<std::string, 3> CarteRessource::getLigneCentrale() const {
    if (getRecto()) {
      return {"|    ", std::to_string(getScore()) + "  ", "    |"};
    }
    return {"|    ", symToStr(getRessourceCentrale()) + DefinirCouleurTexte(getCouleur()), "    |"};
  }
 
std::array<std::string, 3> CarteDepart::getLigneCentrale() const {
      if (getRecto()) {
        return {"|", "           ", "|"};
      }
      return {"| ", symToStr(symbolesCentrauxVerso[0]) + symToStr(symbolesCentrauxVerso[1]) + symToStr(symbolesCentrauxVerso[2]), " |"};
    }








std::vector<CarteObjectif*> CarteFactory::creerObjectifs() {
    std::vector<CarteObjectif*> cartes;
    try {
        cartes.push_back(new CarteObjectif(false, 1, 3, Condition::objet, {}, {Objet::plume, Objet::encre, Objet::parchemin}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 2, 2, Condition::objet, {}, {Objet::parchemin, Objet::parchemin}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 3, 2, Condition::objet, {}, {Objet::encre, Objet::encre}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 4, 2, Condition::objet, {}, {Objet::plume, Objet::plume}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 5, 2, Condition::schema, {}, {}, CodeSchema::diagonaleRouge));
        cartes.push_back(new CarteObjectif(false, 6, 2, Condition::schema, {}, {}, CodeSchema::diagonaleVert));
        cartes.push_back(new CarteObjectif(false, 7, 2, Condition::schema, {}, {}, CodeSchema::diagonaleBleu));
        cartes.push_back(new CarteObjectif(false, 8, 2, Condition::schema, {}, {}, CodeSchema::diagonaleViolet));
        cartes.push_back(new CarteObjectif(false, 9, 3, Condition::schema, {}, {}, CodeSchema::LRougeVert));
        cartes.push_back(new CarteObjectif(false, 10, 3, Condition::schema, {}, {}, CodeSchema::JVertViolet));
        cartes.push_back(new CarteObjectif(false, 11, 3, Condition::schema, {}, {}, CodeSchema::LInvBleuRouge));
        cartes.push_back(new CarteObjectif(false, 12, 3, Condition::schema, {}, {}, CodeSchema::JInvVioletBleu));
        cartes.push_back(new CarteObjectif(false, 13, 2, Condition::ressource, {Ressource::champignon, Ressource::champignon, Ressource::champignon}, {}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 14, 2, Condition::ressource, {Ressource::plante, Ressource::plante, Ressource::plante}, {}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 15, 2, Condition::ressource, {Ressource::insecte, Ressource::insecte, Ressource::insecte}, {}, CodeSchema()));
        cartes.push_back(new CarteObjectif(false, 16, 2, Condition::ressource, {Ressource::animal, Ressource::animal, Ressource::animal}, {}, CodeSchema()));
    } catch (const ExceptionGrave&) {
        libererVecteur(cartes);
        throw;
    }
    return cartes;
}

std::vector<CarteDepart*> CarteFactory::creerDeparts() {
    std::vector<CarteDepart*> cartes;
    try {
        cartes.push_back(new CarteDepart(17, {Coin(1,Etat::visible, Symbole::champignon), Coin(2,Etat::visible, Symbole::plante), Coin(3,Etat::visible, Symbole::insecte), Coin(4,Etat::visible, Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::plante), Coin(3,Etat::visible, Symbole::insecte), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::plante,Symbole::vide,Symbole::vide}, true, TypeCarte::depart, Couleur::gris));
        cartes.push_back(new CarteDepart(18, {Coin(1,Etat::visible, Symbole::plante), Coin(2,Etat::visible, Symbole::animal), Coin(3,Etat::visible, Symbole::champignon), Coin(4,Etat::visible, Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::animal), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::champignon)}, {Symbole::champignon,Symbole::vide,Symbole::vide}, true, TypeCarte::depart, Couleur::gris));
        cartes.push_back(new CarteDepart(19, {Coin(1,Etat::visible, Symbole::insecte), Coin(2,Etat::visible, Symbole::animal), Coin(3,Etat::visible, Symbole::champignon), Coin(4,Etat::visible, Symbole::plante)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::plante,Symbole::champignon, Symbole::vide}, true, TypeCarte::depart, Couleur::gris));
        cartes.push_back(new CarteDepart(20, {Coin(1,Etat::visible, Symbole::plante), Coin(2,Etat::visible, Symbole::insecte), Coin(3,Etat::visible, Symbole::animal), Coin(4,Etat::visible, Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::animal,Symbole::insecte, Symbole::vide}, true, TypeCarte::depart, Couleur::gris));
        cartes.push_back(new CarteDepart(21, {Coin(1,Etat::visible, Symbole::insecte), Coin(2,Etat::visible, Symbole::champignon), Coin(3,Etat::visible, Symbole::plante), Coin(4,Etat::visible, Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::animal,Symbole::insecte, Symbole::plante}, true, TypeCarte::depart, Couleur::gris));
        cartes.push_back(new CarteDepart(22, {Coin(1,Etat::visible, Symbole::champignon), Coin(2,Etat::visible, Symbole::animal), Coin(3,Etat::visible, Symbole::plante), Coin(4,Etat::visible, Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::cache, Symbole::vide), Coin(4,Etat::cache, Symbole::vide)}, {Symbole::plante, Symbole::animal,Symbole::champignon}, true, TypeCarte::depart, Couleur::gris));
    } catch (const ExceptionGrave&) {
        libererVecteur(cartes);
        throw;
    }
    return cartes;
}

std::vector<CarteRessource*> CarteFactory::creerRessources() {
    std::vector<CarteRessource*> cartes;
    try {
        cartes.push_back(new CarteRessource(23, {Coin(1,Etat::visible,Symbole::champignon), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::champignon), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(24, {Coin(1,Etat::visible,Symbole::champignon), Coin(2,Etat::visible,Symbole::champignon), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(25, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::champignon), Coin(4,Etat::visible,Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(26, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::champignon), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(27, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::plume), Coin(3,Etat::visible,Symbole::plante), Coin(4,Etat::visible,Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(28, {Coin(1,Etat::visible,Symbole::encre), Coin(2,Etat::visible,Symbole::champignon), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(29, {Coin(1,Etat::visible,Symbole::champignon), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::visible,Symbole::parchemin), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 0));
        cartes.push_back(new CarteRessource(30, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::champignon), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 1));
        cartes.push_back(new CarteRessource(31, {Coin(1,Etat::visible,Symbole::champignon), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 1));
        cartes.push_back(new CarteRessource(32, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::champignon), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 1));
        cartes.push_back(new CarteRessource(33, {Coin(1,Etat::visible,Symbole::plante), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::plante), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(34, {Coin(1,Etat::visible,Symbole::plante), Coin(2,Etat::visible,Symbole::plante), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(35, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::plante), Coin(4,Etat::visible,Symbole::plante)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(36, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::plante), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::plante)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(37, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::visible,Symbole::plume), Coin(4,Etat::visible,Symbole::plante)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(38, {Coin(1,Etat::visible,Symbole::champignon), Coin(2,Etat::visible,Symbole::plante), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::encre)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(39, {Coin(1,Etat::visible,Symbole::parchemin), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::plante), Coin(4,Etat::visible,Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 0));
        cartes.push_back(new CarteRessource(40, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::plante), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 1));
        cartes.push_back(new CarteRessource(41, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::plante)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 1));
        cartes.push_back(new CarteRessource(42, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::plante), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 1));
        cartes.push_back(new CarteRessource(43, {Coin(1,Etat::visible,Symbole::animal), Coin(2,Etat::visible,Symbole::animal), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(44, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::animal), Coin(4,Etat::visible,Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(45, {Coin(1,Etat::visible,Symbole::animal), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::animal), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(46, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::animal), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(47, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::visible,Symbole::encre), Coin(4,Etat::visible,Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(48, {Coin(1,Etat::visible,Symbole::plante), Coin(2,Etat::visible,Symbole::animal), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::parchemin)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(49, {Coin(1,Etat::visible,Symbole::plume), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::animal), Coin(4,Etat::visible,Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 0));
        cartes.push_back(new CarteRessource(50, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::animal), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 1));
        cartes.push_back(new CarteRessource(51, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 1));
        cartes.push_back(new CarteRessource(52, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::animal), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 1));
        cartes.push_back(new CarteRessource(53, {Coin(1,Etat::visible,Symbole::insecte), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(54, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::insecte), Coin(4,Etat::visible,Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(55, {Coin(1,Etat::visible,Symbole::insecte), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::insecte), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(56, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(57, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::plume), Coin(3,Etat::visible,Symbole::animal), Coin(4,Etat::visible,Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(58, {Coin(1,Etat::visible,Symbole::parchemin), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(59, {Coin(1,Etat::visible,Symbole::insecte), Coin(2,Etat::visible,Symbole::plante), Coin(3,Etat::visible,Symbole::encre), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 0));
        cartes.push_back(new CarteRessource(60, {Coin(1,Etat::visible,Symbole::insecte), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 1));
        cartes.push_back(new CarteRessource(61, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 1));
        cartes.push_back(new CarteRessource(62, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::insecte), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 1));
    } catch (const ExceptionGrave&) {
        libererVecteur(cartes);
        throw;
    }
    return cartes;
}

std::vector<CarteDorure*> CarteFactory::creerDorures() {
    std::vector<CarteDorure*> cartes;
    try {
        cartes.push_back(new CarteDorure(63, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::plume)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 1, {{Ressource::champignon,2},{Ressource::animal,1}}, ConditionScore::plume));
        cartes.push_back(new CarteDorure(64, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::encre), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 1, {{Ressource::champignon,2},{Ressource::plante,1}}, ConditionScore::encre));
        cartes.push_back(new CarteDorure(65, {Coin(1,Etat::visible,Symbole::parchemin), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 1, {{Ressource::champignon,2},{Ressource::insecte,1}}, ConditionScore::parchemin));
        cartes.push_back(new CarteDorure(66, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 2, {{Ressource::champignon,3},{Ressource::animal,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(67, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 2, {{Ressource::champignon,3},{Ressource::plante,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(68, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 2, {{Ressource::champignon,3},{Ressource::insecte,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(69, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::encre), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 3, {{Ressource::champignon,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(70, {Coin(1,Etat::visible,Symbole::plume), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 3, {{Ressource::champignon,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(71, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::parchemin), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 3, {{Ressource::champignon,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(72, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::rouge, 5, {{Ressource::champignon,5}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(73, {Coin(1,Etat::visible,Symbole::plume), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 1, {{Ressource::plante,2},{Ressource::insecte,1}}, ConditionScore::plume));
        cartes.push_back(new CarteDorure(74, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::parchemin), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 1, {{Ressource::plante,2},{Ressource::champignon,1}}, ConditionScore::parchemin));
        cartes.push_back(new CarteDorure(75, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::encre), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 1, {{Ressource::plante,2},{Ressource::animal,1}}, ConditionScore::encre));
        cartes.push_back(new CarteDorure(76, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 2, {{Ressource::plante,3},{Ressource::insecte,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(77, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 2, {{Ressource::plante,3},{Ressource::animal,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(78, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 2, {{Ressource::plante,3},{Ressource::champignon,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(79, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::plume), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 3, {{Ressource::plante,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(80, {Coin(1,Etat::visible,Symbole::parchemin), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 3, {{Ressource::plante,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(81, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::encre), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 3, {{Ressource::plante,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(82, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::vert, 5, {{Ressource::plante,5}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(83, {Coin(1,Etat::visible,Symbole::encre), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 1, {{Ressource::animal,2},{Ressource::insecte,1}}, ConditionScore::encre));
        cartes.push_back(new CarteDorure(84, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::parchemin)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 1, {{Ressource::animal,2},{Ressource::plante,1}}, ConditionScore::parchemin));
        cartes.push_back(new CarteDorure(85, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::plume), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 1, {{Ressource::animal,2},{Ressource::champignon,1}}, ConditionScore::plume));
        cartes.push_back(new CarteDorure(86, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 2, {{Ressource::animal,3},{Ressource::insecte,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(87, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 2, {{Ressource::animal,3},{Ressource::champignon,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(88, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 2, {{Ressource::animal,3},{Ressource::plante,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(89, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::parchemin), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 3, {{Ressource::animal,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(90, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::encre), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 3, {{Ressource::animal,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(91, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::plume)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 3, {{Ressource::animal,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(92, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::bleu, 5, {{Ressource::animal,5}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(93, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::plume), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 1, {{Ressource::insecte,2},{Ressource::plante,1}}, ConditionScore::plume));
        cartes.push_back(new CarteDorure(94, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::parchemin), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 1, {{Ressource::insecte,2},{Ressource::animal,1}}, ConditionScore::parchemin));
        cartes.push_back(new CarteDorure(95, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::encre)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 1, {{Ressource::insecte,2},{Ressource::champignon,1}}, ConditionScore::encre));
        cartes.push_back(new CarteDorure(96, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 2, {{Ressource::insecte,3},{Ressource::animal,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(97, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 2, {{Ressource::insecte,3},{Ressource::plante,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(98, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 2, {{Ressource::insecte,3},{Ressource::champignon,1}}, ConditionScore::coin));
        cartes.push_back(new CarteDorure(99, {Coin(1,Etat::visible,Symbole::encre), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 3, {{Ressource::insecte,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(100, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::parchemin), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 3, {{Ressource::insecte,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(101, {Coin(1,Etat::cache,Symbole::vide), Coin(2,Etat::cache,Symbole::vide), Coin(3,Etat::visible,Symbole::plume), Coin(4,Etat::visible,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 3, {{Ressource::insecte,3}}, ConditionScore::rien));
        cartes.push_back(new CarteDorure(102, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::cache,Symbole::vide), Coin(4,Etat::cache,Symbole::vide)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible,Symbole::vide), Coin(3,Etat::visible,Symbole::vide), Coin(4,Etat::visible,Symbole::vide)}, Couleur::violet, 5, {{Ressource::insecte,5}}, ConditionScore::rien));
    } catch (const ExceptionGrave&) {
        libererVecteur(cartes);
        throw;
    }
    return cartes;
}
