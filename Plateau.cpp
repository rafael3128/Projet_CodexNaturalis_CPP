#include "Plateau.h"
#include <algorithm>

// Retrouver une carte par ses coordonnées 
CarteCoins* Plateau::retrouverCarte(int x, int y) const {
    for (auto* carte : cartesActives) {
        if (carte->getPosx() == x && carte->getPosy() == y) {
            return carte;
        }
    }
    return nullptr;
}

// Compter le nombre de symboles d'une ressource spécifique sur tout le plateau
// 1. Fonction qui compte n'importe quel Symbole sur le plateau
int Plateau::compterSymboles(Symbole sym) const {
    int total = 0;

    for (auto* carte : cartesActives) {
        if (carte == nullptr) continue;

        // Récupérer les coins de la carte selon sa face active (recto ou verso)
        if(carte->getRecto()){
            const auto& coins = carte->getCoinsRecto();

            // Parcourir chaque coin pour compter les symboles visibles
            for (auto* coin : coins) {
                if (coin != nullptr && coin->getEtat() == Etat::visible) {
                    if (coin->getSymbole() == sym) {
                        total++;
                    }
                }
            }
        }

        // Si la carte est jouée au verso, compter aussi les symboles centraux permanents
        if (!carte->getRecto()) {
            if (carte->getType() == TypeCarte::depart) {
                const auto* carteDepart = static_cast<const CarteDepart*>(carte);
                for (Symbole s : carteDepart->getSymbolesCentrauxVerso()) {
                    if (s == sym) {
                        total++;
                    }
                }
            }
            else {
                Symbole symVerso = Symbole::vide;
                switch (carte->getCouleur()) {//convertit couleurs en symboles
                    case Couleur::rouge:  symVerso = Symbole::champignon; break;
                    case Couleur::vert:   symVerso = Symbole::plante; break;
                    case Couleur::bleu:   symVerso = Symbole::animal; break;
                    case Couleur::violet: symVerso = Symbole::insecte; break;
                    case Couleur::gris:   break; // Gris (neutre), pas de ressource centrale
                }
                
                if (symVerso != Symbole::vide && symVerso == sym) {
                    total++;
                }
            }            
        }
    }
    return total;
    }


// 2. Surcharge pour les Ressources (convertit en Symbole et appelle la fonction general)
int Plateau::compterSymboles(Ressource r) const {
    Symbole sym;
    switch (r) {
        case Ressource::insecte:    sym = Symbole::insecte; break;
        case Ressource::animal:     sym = Symbole::animal; break;
        case Ressource::plante:     sym = Symbole::plante; break;
        case Ressource::champignon: sym = Symbole::champignon; break;
    }
    return compterSymboles(sym);
}

// 3. Surcharge pour les Objets (convertit en Symbole et appelle la fonction general)
int Plateau::compterSymboles(Objet o) const {
    Symbole sym;
    switch (o) {
        case Objet::plume:      sym = Symbole::plume; break;
        case Objet::encre:      sym = Symbole::encre; break;
        case Objet::parchemin:  sym = Symbole::parchemin; break;
    }
    return compterSymboles(sym);
}// Vérifier si la condition de la CarteDorure est remplie sur le plateau



// Vérifie la condition pour les cartes dorures
bool Plateau::verifierCondition(CarteDorure* carteDorure) const {
    if (carteDorure == nullptr) return false;

    if(!carteDorure->getRecto()){//la condition de la carte dorure est necessaire que quand la carte est recto
        return true;
    }

    for (const auto& exigence : carteDorure->getConditionPlacement()) {
        if (compterSymboles(exigence.first) < exigence.second) {
            return false;
        }
    }
    return true;
}


// Poser la carte 
int Plateau::poserCarte(CarteCoins* carte, int x, int y) {
    if (carte == nullptr) {
        return -1;
    }

    if (retrouverCarte(x, y) != nullptr) {
        return -1; // Case déjà occupée
    }

    std::vector<Coin*> coinsACouvrir;

    if (begin() != end()) {
        struct VerificationDiagonal {
            int dx, dy;
            int indexCoinVoisin;
        };

        VerificationDiagonal verifs[4] = {
            {-1,  1, 3}, 
            { 1,  1, 2}, 
            {-1, -1, 1}, 
            { 1, -1, 0}  
        };

        bool auMoinsUnCoinValideTrouve = false;

        for (const auto& v : verifs) {
            int nx = x + v.dx;
            int ny = y + v.dy;

            CarteCoins* voisin = retrouverCarte(nx, ny);
            if (voisin != nullptr) {
                const auto& coinsVoisin = voisin->getRecto() ? voisin->getCoinsRecto() : voisin->getCoinsVerso();
                Coin* coinVoisin = coinsVoisin[v.indexCoinVoisin];

                if (coinVoisin != nullptr) {
                    if (coinVoisin->getEtat() == Etat::visible) {
                        auMoinsUnCoinValideTrouve = true;
                        coinsACouvrir.push_back(coinVoisin); 
                    } else {
                        return -1; // Le coin existe mais n'est pas visible
                    }
                }
            }
        }

        if (!auMoinsUnCoinValideTrouve) {
            return -1; // Aucun appui valide trouvé
        }
    }

// --- CALCUL DES POINTS SELON LE TYPE DE CARTE ET SA FACE ---
    if (carte->getType() == TypeCarte::dorure && carte->getRecto()) {
        CarteDorure* carteDorure = static_cast<CarteDorure*>(carte);
        // La condition de placement se vérifie sur le plateau ACTUEL (sans la carte)
        if (!verifierCondition(carteDorure)) {
            return -1; // Condition de ressources non satisfaite
        }
    }

    const int pointsGagnes = calculerScorePlacement(carte, coinsACouvrir.size());
    
    // --- VALIDATION RÉUSSIE ---
    for (Coin* coin : coinsACouvrir) {
        coin->couvrir();
    }

    carte->setPlacer();
    carte->setPosition(x, y);

    cartesActives.push_back(carte);

    return pointsGagnes; // Retourne -1 si erreur (géré plus haut), 0 ou le score calculé > 0
}


int Plateau::calculerScorePlacement(const CarteCoins* carte, std::size_t nbCoinsCouverts) const {
    if (carte == nullptr) {
        return 0;
    }

    // 1. CarteDorure jouée au RECTO
    if (carte->getType() == TypeCarte::dorure && carte->getRecto()) {
        const auto* carteDorure = static_cast<const CarteDorure*>(carte);
        const unsigned int scoreBase = carteDorure->getScore();
        const ConditionScore cond = carteDorure->getConditionScore();

        if (cond == ConditionScore::rien) {
            return static_cast<int>(scoreBase);
        }

        if (cond == ConditionScore::plume || cond == ConditionScore::encre || cond == ConditionScore::parchemin) {
            Objet obj;
            Symbole symObjet;

            if (cond == ConditionScore::plume) {
                obj = Objet::plume;
                symObjet = Symbole::plume;
            } else if (cond == ConditionScore::encre) {
                obj = Objet::encre;
                symObjet = Symbole::encre;
            } else {
                obj = Objet::parchemin;
                symObjet = Symbole::parchemin;
            }

            // Objets déjà présents sur le plateau
            const int nbObjetsPlateau = compterSymboles(obj);

            // Objets présents sur la carte dorure elle-même (face recto)
            int nbObjetsSurCarte = 0;
            for (const Coin* coin : carte->getCoinsRecto()) {
                if (coin != nullptr && coin->getEtat() == Etat::visible && coin->getSymbole() == symObjet) {
                    nbObjetsSurCarte++;
                }
            }

            return static_cast<int>(scoreBase) * (nbObjetsPlateau + nbObjetsSurCarte);
        }

        if (cond == ConditionScore::coin) {
            return static_cast<int>(scoreBase) * static_cast<int>(nbCoinsCouverts);
        }

        return 0;
    }

    // 2. CarteRessource jouée au RECTO
    if (carte->getType() == TypeCarte::ressource && carte->getRecto()) {
        const auto* carteRessource = static_cast<const CarteRessource*>(carte);
        return static_cast<int>(carteRessource->getScore());
    }

    // 3. Cartes au verso ou CarteDepart : 0 point à la pose
    return 0;
}

int Plateau::evaluerObjectif(const CarteObjectif* carte) const {
    if (carte == nullptr) {
        return 0;
    }

    if (carte->getCondition() == Condition::objet) {
        const auto exigences = carte->getObjet();
        if (exigences.empty()) {
            return 0;
        }

        const std::array<Objet, 3> objets = {{Objet::plume, Objet::encre, Objet::parchemin}};
        for (Objet objet : objets) {
            const int quantiteRequise = static_cast<int>(std::count(exigences.begin(), exigences.end(), objet));
            if (compterSymboles(objet) < quantiteRequise) {
                return 0;
            }
        }
        return static_cast<int>(carte->getScore());
    }

    if (carte->getCondition() == Condition::ressource) {
        const auto exigences = carte->getRessource();
        if (exigences.empty()) {
            return 0;
        }

        const std::array<Ressource, 4> ressources = {{
            Ressource::insecte, Ressource::animal, Ressource::plante, Ressource::champignon
        }};
        for (Ressource ressource : ressources) {
            const int quantiteRequise = static_cast<int>(std::count(exigences.begin(), exigences.end(), ressource));
            if (compterSymboles(ressource) < quantiteRequise) {
                return 0;
            }
        }
        return static_cast<int>(carte->getScore());
    }

    for (Schema schema : carte->getSchema()) {
        const DefinitionSchema* definition = trouverDefinitionSchema(schema);
        if (definition == nullptr) {
            continue;
        }

        for (const CarteCoins* ancre : cartesActives) {
            if (ancre == nullptr || ancre->getCouleur() != definition->cartes[0].couleur) {
                continue;
            }

            std::array<const CarteCoins*, 3> cartesMotif{};
            bool correspondance = true;
            for (std::size_t index = 0; index < definition->cartes.size(); ++index) {
                const auto& partie = definition->cartes[index];
                cartesMotif[index] = retrouverCarte(ancre->getPosx() + partie.dx,
                                                    ancre->getPosy() + partie.dy);
                if (cartesMotif[index] == nullptr || cartesMotif[index]->getCouleur() != partie.couleur) {
                    correspondance = false;
                    break;
                }
            }

            if (correspondance && cartesMotif[0] != cartesMotif[1]
                && cartesMotif[0] != cartesMotif[2] && cartesMotif[1] != cartesMotif[2]) {
                return definition->points;
            }
        }
    }

    return 0;
}
