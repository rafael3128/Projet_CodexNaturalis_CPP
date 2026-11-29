#include "Plateau.h"
#include <algorithm>
#include <ostream>

void Plateau::afficher(std::ostream& sortie) const {
    const CarteCoins* premiereCarte = nullptr;
    int minX = 0;
    int maxX = 0;
    int minY = 0;
    int maxY = 0;

    for (const CarteCoins* carte : cartesActives) {
        if (carte == nullptr) continue;
        if (premiereCarte == nullptr) {
            premiereCarte = carte;
            minX = maxX = carte->getPosx();
            minY = maxY = carte->getPosy();
            continue;
        }
        minX = std::min(minX, carte->getPosx());
        maxX = std::max(maxX, carte->getPosx());
        minY = std::min(minY, carte->getPosy());
        maxY = std::max(maxY, carte->getPosy());
    }

    if (premiereCarte == nullptr) {
        sortie << "Plateau vide.\n";
        return;
    }

    constexpr int pasHorizontal = 10;
    constexpr int pasVertical = 4;
    constexpr std::size_t largeurCarte = 13;
    constexpr std::size_t hauteurCarte = 5;
    const std::size_t largeur = static_cast<std::size_t>(maxX - minX) * pasHorizontal + largeurCarte;
    const std::size_t hauteur = static_cast<std::size_t>(maxY - minY) * pasVertical + hauteurCarte;
    std::vector<std::vector<char>> dessin(hauteur, std::vector<char>(largeur, ' '));
    std::vector<std::vector<int>> proprietaires(hauteur, std::vector<int>(largeur, -1));

    for (std::size_t index = 0; index < cartesActives.size(); ++index) {
        const CarteCoins* carte = cartesActives[index];
        if (carte == nullptr) continue;

        const auto& coins = carte->getRecto() ? carte->getCoinsRecto() : carte->getCoinsVerso();
        const auto afficherCoin = [](const Coin* coin) {
            if (coin == nullptr) return std::string("???");
            if (coin->getEtat() == Etat::recouvert) return std::string("###");
            if (coin->getEtat() == Etat::cache) return std::string("   ");

            switch (coin->getSymbole()) {
                case Symbole::insecte: return std::string("Ins");
                case Symbole::animal: return std::string("Ani");
                case Symbole::plante: return std::string("Pla");
                case Symbole::champignon: return std::string("Cha");
                case Symbole::plume: return std::string("Plu");
                case Symbole::encre: return std::string("Enc");
                case Symbole::parchemin: return std::string("Par");
                case Symbole::vide: return std::string("   ");
            }
            return std::string("???");
        };

        std::string etiquette = "#" + std::to_string(carte->getId());
        constexpr std::size_t largeurInterieure = 11;
        if (etiquette.size() > largeurInterieure) etiquette.resize(largeurInterieure);
        const std::size_t espacesGauche = (largeurInterieure - etiquette.size()) / 2;
        etiquette = std::string(espacesGauche, ' ') + etiquette;
        etiquette += std::string(largeurInterieure - etiquette.size(), ' ');

        const std::array<std::string, hauteurCarte> lignes = {{
            afficherCoin(coins[0]) + "-------" + afficherCoin(coins[1]),
            "|           |",
            "|" + etiquette + "|",
            "|           |",
            afficherCoin(coins[2]) + "-------" + afficherCoin(coins[3])
        }};

        const std::size_t origineX = static_cast<std::size_t>(carte->getPosx() - minX) * pasHorizontal;
        const std::size_t origineY = static_cast<std::size_t>(maxY - carte->getPosy()) * pasVertical;
        for (std::size_t y = 0; y < hauteurCarte; ++y) {
            for (std::size_t x = 0; x < largeurCarte; ++x) {
                dessin[origineY + y][origineX + x] = lignes[y][x];
                proprietaires[origineY + y][origineX + x] = static_cast<int>(index);
            }
        }
    }

    const auto couleurTerminal = [](Couleur couleur) {
        switch (couleur) {
            case Couleur::rouge: return "\033[31m";
            case Couleur::vert: return "\033[32m";
            case Couleur::bleu: return "\033[34m";
            case Couleur::violet: return "\033[35m";
            case Couleur::gris: return "\033[37m";
        }
        return "\033[0m";
    };

    sortie << "Plateau (superposition dans l'ordre de pose) :\n";
    for (std::size_t y = 0; y < hauteur; ++y) {
        int proprietaireCourant = -1;
        for (std::size_t x = 0; x < largeur; ++x) {
            const int proprietaire = proprietaires[y][x];
            if (proprietaire != proprietaireCourant) {
                if (proprietaireCourant >= 0) sortie << "\033[0m";
                proprietaireCourant = proprietaire;
                if (proprietaireCourant >= 0) {
                    sortie << couleurTerminal(cartesActives[static_cast<std::size_t>(proprietaireCourant)]->getCouleur());
                }
            }
            sortie << dessin[y][x];
        }
        if (proprietaireCourant >= 0) sortie << "\033[0m";
        sortie << '\n';
    }

}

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

    switch (carte->getCondition()) {
        case Condition::objet:
        case Condition::ressource:
            return evaluerObjectifSymboles(carte);
        case Condition::schema:
            return evaluerObjectifSchema(carte);
    }

    return 0;
}

int Plateau::evaluerObjectifSymboles(const CarteObjectif* carte) const {
    const auto evaluerCondition = [this, score = static_cast<int>(carte->getScore())](const auto& exigences, const auto& elements) {
        if (exigences.empty()) {
            return 0;
        }

        int repetitions = 0;
        bool premierElementRequis = true;
        for (const auto element : elements) {
            const int quantiteRequise = static_cast<int>(std::count(exigences.begin(), exigences.end(), element));
            if (quantiteRequise > 0) {
                const int repetitionsElement = compterSymboles(element) / quantiteRequise;
                if (premierElementRequis || repetitionsElement < repetitions) {
                    repetitions = repetitionsElement;
                    premierElementRequis = false;
                }
            }
        }
        return repetitions * score;
    };

    if (carte->getCondition() == Condition::objet) {
        const std::array<Objet, 3> objets = {{Objet::plume, Objet::encre, Objet::parchemin}};
        return evaluerCondition(carte->getObjet(), objets);
    }

    if (carte->getCondition() == Condition::ressource) {
        const std::array<Ressource, 4> ressources = {{
            Ressource::insecte, Ressource::animal, Ressource::plante, Ressource::champignon
        }};
        return evaluerCondition(carte->getRessource(), ressources);
    }

    return 0;
}

int Plateau::evaluerObjectifSchema(const CarteObjectif* carte) const {
    const DefinitionSchema* definition = obtenirDefinitionSchema(carte->getSchema());
    if (definition == nullptr) {
        return 0;
    }

    int occurrences = 0;
    for (const CarteCoins* ancre : cartesActives) {
        if (ancre == nullptr || ancre->getCouleur() != definition->parties[0].couleur) {
            continue;
        }

        bool correspondance = true;
        for (const PartieSchema& partie : definition->parties) {
            const CarteCoins* carteMotif = retrouverCarte(ancre->getPosx() + partie.dx,
                                                          ancre->getPosy() + partie.dy);
            if (carteMotif == nullptr || carteMotif->getCouleur() != partie.couleur) {
                correspondance = false;
                break;
            }
        }
        if (correspondance) {
            ++occurrences;
        }
    }

    return occurrences * static_cast<int>(carte->getScore());
}
