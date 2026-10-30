#include "Plateau.h"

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
            if (const auto* carteDepart = dynamic_cast<const CarteDepart*>(carte)) {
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
        if (compterSymboles(exigence.ressource) < exigence.quantite) {
            return false;
        }
    }
    return true;
}



// Poser la carte 
bool Plateau::poserCarte(CarteCoins* carte, int x, int y) {//il faut que l'attrbut recto de la carte soit deja defini
    // 1. Vérification pointeur valide  
    if (carte == nullptr) {
        return false;
    }

    // 2. Vérification que la case est libre 
    if (retrouverCarte(x, y) != nullptr) {
        return false; // Case déjà occupée
    }

    // Tableau temporaire pour stocker les coins des voisins qui vont être recouverts
    std::vector<Coin*> coinsACouvrir;

    // 3. Si le plateau n'est pas vide, on vérifie l'adjacence et les coins
    if (!cartesActives.empty()) {

        // Vérification et collecte des coins des voisins
        struct VerificationDiagonal {
            int dx, dy;
            int indexCoinVoisin;
        };

        VerificationDiagonal verifs[4] = {
            {-1,  1, 3}, // Haut-Gauche
            { 1,  1, 2}, // Haut-Droite
            {-1, -1, 1}, // Bas-Gauche
            { 1, -1, 0}  // Bas-Droite
        };

        bool auMoinsUnCoinValideTrouve = false;//il faut qu'il y ait au moins un coin valide et aucun coin invalide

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
                        coinsACouvrir.push_back(coinVoisin); // On stocke pour plus tard
                    } else {
                        return false; // Le coin existe mais n'est pas visible (invalide)
                    }
                }
            }
        }

        if (!auMoinsUnCoinValideTrouve) {
            return false; // Aucun appui valide trouvé
        }
    }

    // 4. Si c'est une CarteDorure, on délègue la vérification de sa condition
    CarteDorure* carteDorure = dynamic_cast<CarteDorure*>(carte);
    if (carteDorure != nullptr) {
        if (!verifierCondition(carteDorure)) {
            return false; // Condition de ressources non satisfaite sur le plateau
        }
    }

    // TOUTES LES VÉRIFICATIONS SONT VALIDÉES AVEC SUCCÈS 

    // 5. On met à jour l'état des coins stockés dans le tableau (deviennent recouverts)
    for (Coin* coin : coinsACouvrir) {
        coin->setEtat(Etat::recouvert);
    }

    // 6. Mise à jour des coordonnées de la carte
    carte->setPosx(x);
    carte->setPosy(y);
    carte->setPlacee(true);

    // 7. Ajout effectif de la carte au vecteur des cartes actives
    cartesActives.push_back(carte);
    return true;
}