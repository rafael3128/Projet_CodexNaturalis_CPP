#include"joueur.h"
#include <algorithm>
#include <sstream>
// --------- code source de joueur et main --------------

// MÉTHODES POUR JOUEUR


Joueur::Joueur(size_t id, const std::string& nom, CouleurPion c): 
    id(id), nom(nom), score(0),plateau(new Plateau()), main(new Main()), pion(new Pion(c)) {}

Joueur::~Joueur() {
    delete plateau;
    delete main;
    delete pion;
}


void Joueur::majScore(int point){
    if (point > 0) {
        score += point;
    }
}

int Joueur::calculScoreFinal() {
    int scoreBonus = 0;

    const CarteObjectif* objSecret = main->getCarteObjectifSecret();
    if (objSecret != nullptr) {
        scoreBonus += plateau->evaluerObjectif(objSecret);
    }

    for (const CarteObjectif* objCommun : main->getCartesObjectifsCommuns()) {
        if (objCommun != nullptr) {
            scoreBonus += plateau->evaluerObjectif(objCommun);
        }
    }

    return score + scoreBonus;
}

// fonction évaluerobjectif encore a définir dans la classe plateau ? 








// MÉTHODES POUR MAIN

void Main::ajouter_carte_main(Carte *c ){
    if (c == nullptr){
        throw ExceptionRetry("Aucune carte à piocher");
    }
    if (nbCarte == maxCarte){
        throw ExceptionRetry("La main est pleine, impossible de piocher");
    } else {
        carteMain[nbCarte++] = c;
    }
}

void Main::main_depart(Pioche& pioche) {
    while (nbCarte < maxCarte) {
        Carte* nouvelleCarte = pioche.piocher();
        ajouter_carte_main(nouvelleCarte);
    }
}

const Carte* Main::retirer_carte_main(int indice){
    if (indice < 0 || indice >= nbCarte)
        return nullptr;
    else {
        auto retour = carteMain[indice];
        for (int i = indice; i<nbCarte-1;i++){
            carteMain[i] = carteMain[i+1];
        }
        nbCarte--;
        carteMain[nbCarte] = nullptr;

        
        return retour; 
    }
}

void Main::ajouter_carte_objectif_commun(CarteObjectif *c) {
    if (c == nullptr) {
        throw ExceptionGrave("Impossible d'ajouter une carte objectif commun vide.");
    }
    if (cartesObjectifsCommuns.size() >= 2) {
        throw std::out_of_range("Il y a déjà 2 cartes objectifs communs.");
    }
    cartesObjectifsCommuns.push_back(c);
}

void Main::ajouter_carte_objectif_secret(CarteObjectif *c) {
    if (c == nullptr) {
        throw ExceptionGrave("Impossible d'ajouter une carte objectif secret vide.");
    }
    carteObjectifSecret = c;
}


namespace {
    std::size_t longueurVisible(const std::string& s) {
        std::size_t len = 0;
        bool dansEscape = false;
        for (unsigned char c : s) {
            if (c == '\033') {
                dansEscape = true;
            } else if (dansEscape) {
                if (c == 'm') dansEscape = false;
            } else if ((c & 0xC0) != 0x80) { // gère aussi les accents UTF-8
                ++len;
            }
        }
        return len;
    }
}

void Main::afficher(std::ostream& sortie) const {
    sortie << "Main (" << nbCarte << "/" << maxCarte << " cartes) :\n\n";

    if (nbCarte == 0) {
        sortie << "  (Aucune carte en main)\n";
    } else {
        for (int i = 0; i < nbCarte; ++i) {
            Carte* carte = carteMain[i];
            if (carte == nullptr) {
                sortie << "[" << i << "] Vide\n";
                continue;
            }

            if (auto* cc = dynamic_cast<CarteCoins*>(carte)) {
                sortie << "[" << i << "] Carte #" << cc->getId() << " : " << cc->getType() << "\n";

                bool etaitRecto = cc->getRecto();

                // 1. Capturer les 3 lignes du Recto
                if (!etaitRecto) cc->Retourner();
                std::string lignesRecto[3];
                std::size_t maxLargeur = 5; // largeur min pour le titre "Recto"
                for (int ligne = 0; ligne < 3; ++ligne) {
                    std::ostringstream oss;
                    cc->afficher(ligne, oss);
                    lignesRecto[ligne] = oss.str();
                    maxLargeur = std::max(maxLargeur, longueurVisible(lignesRecto[ligne]));
                }

                // 2. Capturer les 3 lignes du Verso
                cc->Retourner();
                std::string lignesVerso[3];
                for (int ligne = 0; ligne < 3; ++ligne) {
                    std::ostringstream oss;
                    cc->afficher(ligne, oss);
                    lignesVerso[ligne] = oss.str();
                }

                // 3. Remettre la carte dans son état initial
                if (etaitRecto) cc->Retourner();

                // 4. Afficher Recto et Verso côte à côte
                const std::size_t espacement = 4;
                sortie << "  Recto" << std::string(maxLargeur - 5 + espacement, ' ') << "Verso\n";
                for (int ligne = 0; ligne < 3; ++ligne) {
                    std::size_t padding = maxLargeur - longueurVisible(lignesRecto[ligne]) + espacement;
                    sortie << "  " << lignesRecto[ligne]
                           << std::string(padding, ' ')
                           << lignesVerso[ligne] << '\n';
                }
                sortie << '\n';
            } else {
                sortie << "[" << i << "] Carte #" << carte->getId() << " :\n";
                for (int ligne = 0; ligne < 3; ++ligne) {
                    carte->afficher(ligne, sortie);
                    sortie << '\n';
                }
            }
        }
    }

    sortie << "Objectif secret : ";
    if (carteObjectifSecret != nullptr) {
        carteObjectifSecret->afficher(-1, sortie);
    } else {
        sortie << "Aucun\n";
    }

    sortie << "Objectifs communs :\n";
    if (cartesObjectifsCommuns.empty()) {
        sortie << "  Aucun\n";
    } else {
        for (CarteObjectif* obj : cartesObjectifsCommuns) {
            if (obj != nullptr) {
                sortie << "  - ";
                obj->afficher(-1, sortie);
            }
        }
    }
}