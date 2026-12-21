#include "Plateau.h"
#include <algorithm>
#include <ostream>
#include <unordered_set>

namespace {
    struct VerificationDiagonal {
        int dx, dy;
        int indexCoinVoisin;
    };

    constexpr VerificationDiagonal verifsDiagonales[4] = {
        {-1,  1, 3},
        { 1,  1, 2},
        {-1, -1, 1},
        { 1, -1, 0}
    };
}

void Plateau::afficher(std::ostream& sortie) const {
    if (!sortie) {
        throw ExceptionGrave("Le flux de sortie du plateau est invalide");
    }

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

    --minX;
    ++maxX;
    --minY;
    ++maxY;

    const std::size_t largeur = static_cast<std::size_t>(maxX - minX + 1);
    const std::size_t hauteur = static_cast<std::size_t>(maxY - minY + 1);
    std::vector<std::vector<CarteCoins*>> grille(hauteur, std::vector<CarteCoins*>(largeur, nullptr));

    for (CarteCoins* carte : cartesActives) {
        if (carte == nullptr) continue;
        const std::size_t colonne = static_cast<std::size_t>(carte->getPosx() - minX);
        const std::size_t rangee = static_cast<std::size_t>(maxY - carte->getPosy());
        grille[rangee][colonne] = carte;
    }

    constexpr std::size_t largeurCase = 12;
    sortie << "Plateau\n";
    for (std::size_t rangee = 0; rangee < hauteur; ++rangee) {
        for (std::size_t colonne = 0; colonne < largeur; ++colonne) {
            sortie << "+------------";
        }
        sortie << "+\n";

        for (std::size_t colonne = 0; colonne < largeur; ++colonne) {
            const int x = minX + static_cast<int>(colonne);
            const int y = maxY - static_cast<int>(rangee);
            std::string etiquette = "(" + std::to_string(x) + "," + std::to_string(y) + ")";
            if (grille[rangee][colonne] != nullptr) {
                etiquette += " #" + std::to_string(grille[rangee][colonne]->getId());
            }
            if (etiquette.size() > largeurCase) etiquette.resize(largeurCase);
            sortie << '|' << etiquette << std::string(largeurCase - etiquette.size(), ' ');
        }
        sortie << "|\n";
    }
    for (std::size_t colonne = 0; colonne < largeur; ++colonne) {
        sortie << "+------------";
    }
    sortie << "+\n";

    for (std::size_t rangee = 0; rangee < hauteur; ++rangee) {
        for (std::size_t colonne = 0; colonne < largeur; ++colonne) {
            CarteCoins* carte = grille[rangee][colonne];
            if (carte == nullptr) continue;
            sortie << "Carte en (" << carte->getPosx() << ", " << carte->getPosy() << ") :\n";
            for (int ligne = 0; ligne < 3; ++ligne) {
                carte->afficher(ligne, sortie);
                sortie << '\n';
            }
        }
    }
}


// Retrouver une carte par ses coordonnées 
CarteCoins* Plateau::retrouverCarte(int x, int y) const {
    for (auto* carte : cartesActives) {
        if (carte != nullptr && carte->getPosx() == x && carte->getPosy() == y) {
            return carte;
        }
    }
    return nullptr;
}

bool Plateau::peutPoserA(int x, int y) const {
    if (retrouverCarte(x, y) != nullptr) {
        return false;
    }

    if (cartesActives.empty()) {
        return true;
    }

    bool auMoinsUnCoinValide = false;
    for (const auto& v : verifsDiagonales) {
        const CarteCoins* voisin = retrouverCarte(x + v.dx, y + v.dy);
        if (voisin != nullptr) {
            const auto& coinsVoisin = voisin->getRecto() ? voisin->getCoinsRecto() : voisin->getCoinsVerso();
            if (coinsVoisin[v.indexCoinVoisin].getEtat() == Etat::visible) {
                auMoinsUnCoinValide = true;
            } else {
                return false;
            }
        }
    }
    return auMoinsUnCoinValide;
}

// Compter le nombre de symboles d'une ressource spécifique sur tout le plateau
// 1. Fonction qui compte n'importe quel Symbole sur le plateau
int Plateau::compterSymboles(Symbole sym) const {
    if (sym == Symbole::vide) {
        return 0;
    }

    int total = 0;

    for (auto* carte : cartesActives) {
        if (carte == nullptr) continue;

        // Récupérer les coins de la carte selon sa face active (recto ou verso)
        const auto& coins = carte->getRecto() ? carte->getCoinsRecto() : carte->getCoinsVerso();
        for (const Coin& coin : coins) {
            if (coin.getEtat() == Etat::visible && coin.getSymbole() == sym) {
                total++;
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
    if (carteDorure == nullptr) {
        throw ExceptionGrave("Impossible de vérifier la condition d'une carte dorure nulle");
    }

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
        throw ExceptionGrave("Impossible de poser une carte nulle");
    }

    if (retrouverCarte(x, y) != nullptr) {
        throw ExceptionRetry("Case déjà occupée : impossible de poser une carte à ces coordonnées.");
    }

    std::vector<Coin*> coinsACouvrir;

    if (begin() != end()) {
        bool auMoinsUnCoinValideTrouve = false;

        for (const auto& v : verifsDiagonales) {
            int nx = x + v.dx;
            int ny = y + v.dy;

            CarteCoins* voisin = retrouverCarte(nx, ny);
            if (voisin != nullptr) {
                auto& coinsVoisin = voisin->getRecto() ? voisin->getCoinsRecto() : voisin->getCoinsVerso();
                Coin& coinVoisin = coinsVoisin[v.indexCoinVoisin];

                if (coinVoisin.getEtat() == Etat::visible) {
                    auMoinsUnCoinValideTrouve = true;
                    coinsACouvrir.push_back(&coinVoisin);
                } else {
                    throw ExceptionRetry("Placement impossible : un coin adjacent est caché ou déjà recouvert.");
                }
            }
        }

        if (!auMoinsUnCoinValideTrouve) {
            throw ExceptionRetry("Placement impossible : la carte doit recouvrir au moins un coin visible en diagonale.");
        }
    }

// --- CALCUL DES POINTS SELON LE TYPE DE CARTE ET SA FACE ---
    if (carte->getType() == TypeCarte::dorure && carte->getRecto()) {
        CarteDorure* carteDorure = static_cast<CarteDorure*>(carte);
        // La condition de placement se vérifie sur le plateau ACTUEL (sans la carte)
        if (!verifierCondition(carteDorure)) {
            throw ExceptionRetry("Ressources insuffisantes sur le plateau pour poser cette carte Dorure.");
        }
    }

    // --- VALIDATION RÉUSSIE ---
    // Couvrir les coins avant le calcul de score pour ne pas compter un objet recouvert
    for (Coin* coin : coinsACouvrir) {
        coin->couvrir();
    }

    const int pointsGagnes = calculerScorePlacement(carte, coinsACouvrir.size());

    carte->setPlacer();
    carte->setPosition(x, y);

    cartesActives.push_back(carte);

    return pointsGagnes;
}


int Plateau::calculerScorePlacement(const CarteCoins* carte, std::size_t nbCoinsCouverts) const {
    if (carte == nullptr) {
        throw ExceptionGrave("Impossible de calculer le score d'une carte nulle");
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
            for (const Coin& coin : carte->getCoinsRecto()) {
                if (coin.getEtat() == Etat::visible && coin.getSymbole() == symObjet) {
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
        throw ExceptionGrave("Impossible d'évaluer un objectif nul");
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
    if (carte == nullptr) {
        throw ExceptionGrave("Impossible d'évaluer les symboles d'un objectif nul");
    }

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
    if (carte == nullptr) {
        throw ExceptionGrave("Impossible d'évaluer le schéma d'un objectif nul");
    }

    const DefinitionSchema* definition = obtenirDefinitionSchema(carte->getSchema());
    if (definition == nullptr) {
        throw ExceptionGrave("Le code de schéma de l'objectif est invalide");
    }

    // 1. Recenser tous les triplets de cartes correspondant au motif
    std::vector<std::array<const CarteCoins*, 3>> motifs;
    for (const CarteCoins* ancre : cartesActives) {
        if (ancre == nullptr || ancre->getCouleur() != definition->parties[0].couleur) {
            continue;
        }

        std::array<const CarteCoins*, 3> triplet = { nullptr, nullptr, nullptr };
        bool correspondance = true;
        for (std::size_t idx = 0; idx < definition->parties.size(); ++idx) {
            const PartieSchema& partie = definition->parties[idx];
            const CarteCoins* carteMotif = retrouverCarte(ancre->getPosx() + partie.dx,
                                                          ancre->getPosy() + partie.dy);
            if (carteMotif == nullptr || carteMotif->getCouleur() != partie.couleur) {
                correspondance = false;
                break;
            }
            triplet[idx] = carteMotif;
        }
        if (correspondance) {
            motifs.push_back(triplet);
        }
    }

    // 2. Calculer le nombre maximal de motifs disjoints (une carte ne peut compter qu'une fois par objectif)
    std::unordered_set<const CarteCoins*> utilisees;
    int maxOccurrences = 0;

    const auto explorer = [&](auto& self, std::size_t index, int courant) -> void {
        if (courant > maxOccurrences) {
            maxOccurrences = courant;
        }
        if (index >= motifs.size()) {
            return;
        }
        if (courant + static_cast<int>(motifs.size() - index) <= maxOccurrences) {
            return;
        }

        const auto& motif = motifs[index];
        const bool disponible = (utilisees.find(motif[0]) == utilisees.end())
                             && (utilisees.find(motif[1]) == utilisees.end())
                             && (utilisees.find(motif[2]) == utilisees.end());

        if (disponible) {
            utilisees.insert(motif[0]);
            utilisees.insert(motif[1]);
            utilisees.insert(motif[2]);
            self(self, index + 1, courant + 1);
            utilisees.erase(motif[0]);
            utilisees.erase(motif[1]);
            utilisees.erase(motif[2]);
        }

        self(self, index + 1, courant);
    };

    explorer(explorer, 0, 0);
    return maxOccurrences * static_cast<int>(carte->getScore());
}
