#include "Tybor.h"
#include "Jeu.h"
#include <array>
#include <iostream>
#include <unordered_set>
#include <vector>

namespace {
    // Exécute le choix de Tybor sur une colonne donnée du marché (0 = gauche, 1 = droite)
    void jouerColonne(Tybor& tybor, Jeu& jeu, unsigned int colonne, bool bloquerObjectifs) {
        CarteDorure* dorure = jeu.getDorureVisible(colonne);

        if (dorure != nullptr && tybor.possedeLesRessources(dorure->getConditionPlacement())) {
            std::cout << "  Colonne " << (colonne + 1)
                      << ": Tybor défausse une carte dorure et gagne "
                      << dorure->getScore() << " points.\n";
            tybor.ajouterPoints(jeu, dorure->getScore());
            jeu.prendreDorureVisible(colonne);
            jeu.verifierDeclenchementFin(true);
            return;
        }

        if (bloquerObjectifs && dorure != nullptr
            && (dorure->getScore() == 5
                || tybor.correspondAUnObjectifCommun(jeu, *dorure))) {
            dorure->Retourner();
            Ressource ressource = Tybor::ressourceDeCouleur(dorure->getCouleur());
            tybor.ajouterRessource(ressource);
            std::cout << "  Colonne " << (colonne + 1)
                      << ": Tybor prend une carte dorure face verso ("
                      << ressource << ").\n";
            jeu.prendreDorureVisible(colonne);
            return;
        }

        CarteRessource* ressource = jeu.getRessourceVisible(colonne);
        if (ressource != nullptr) {
            ressource->Retourner();
            Ressource symbole = Tybor::ressourceDeCouleur(ressource->getCouleur());
            tybor.ajouterRessource(symbole);
            std::cout << "  Colonne " << (colonne + 1)
                      << ": Tybor prend une carte ressource face verso ("
                      << symbole << ").\n";
            jeu.prendreRessourceVisible(colonne);
        }
    }

    // Évalue la priorité d'une colonne pour la stratégie Difficile
    int evaluerPrioriteColonne(const Tybor& tybor, const Jeu& jeu, unsigned int colonne) {
        CarteDorure* dorure = jeu.getDorureVisible(colonne);
        if (dorure == nullptr) return 0;

        if (tybor.possedeLesRessources(dorure->getConditionPlacement())) {
            return 100 + static_cast<int>(dorure->getScore());
        }
        if (dorure->getScore() == 5) {
            return 50;
        }
        if (tybor.correspondAUnObjectifCommun(jeu, *dorure)) {
            return 40;
        }
        return 10;
    }
}

// --- Implémentations des 3 stratégies concrètes ---

void StrategieTyborFacile::executerTour(Tybor& tybor, Jeu& jeu) const {
    for (unsigned int colonne = 0; colonne < 2; ++colonne) {
        jouerColonne(tybor, jeu, colonne, false);
    }
}

void StrategieTyborNormal::executerTour(Tybor& tybor, Jeu& jeu) const {
    for (unsigned int colonne = 0; colonne < 2; ++colonne) {
        jouerColonne(tybor, jeu, colonne, true);
    }
}

void StrategieTyborDifficile::executerTour(Tybor& tybor, Jeu& jeu) const {
    std::array<unsigned int, 2> ordre = { 0u, 1u };
    if (evaluerPrioriteColonne(tybor, jeu, 1u) > evaluerPrioriteColonne(tybor, jeu, 0u)) {
        ordre = { 1u, 0u };
    }
    for (unsigned int colonne : ordre) {
        jouerColonne(tybor, jeu, colonne, true);
    }
}

// --- Implémentation du contexte Tybor ---

std::unique_ptr<StrategieTybor> Tybor::creerStrategie(NiveauTybor niveau) {
    switch (niveau) {
        case NiveauTybor::Facile:
            return std::make_unique<StrategieTyborFacile>();
        case NiveauTybor::Normal:
            return std::make_unique<StrategieTyborNormal>();
        case NiveauTybor::Difficile:
            return std::make_unique<StrategieTyborDifficile>();
    }
    throw ExceptionGrave("Niveau de difficulté inconnu pour Tybor.");
}

Tybor::Tybor(NiveauTybor niveau)
    : Tybor(creerStrategie(niveau)) {}

Tybor::Tybor(std::unique_ptr<StrategieTybor> strat)
    : pion(CouleurPion::Violet), strategie(std::move(strat)) {
    if (strategie == nullptr) {
        throw ExceptionGrave("La stratégie de Tybor ne peut pas être nulle.");
    }
    unsigned int scoreInit = strategie->getScoreInitial();
    if (scoreInit > 0) {
        score = scoreInit;
        pion.avancer(static_cast<int>(scoreInit));
    }
}

void Tybor::setStrategie(std::unique_ptr<StrategieTybor> nouvelleStrategie) {
    if (nouvelleStrategie == nullptr) {
        throw ExceptionGrave("Impossible d'affecter une stratégie nulle à Tybor.");
    }
    strategie = std::move(nouvelleStrategie);
}

Ressource Tybor::ressourceDeCouleur(Couleur couleur) {
    switch (couleur) {
        case Couleur::rouge: return Ressource::champignon;
        case Couleur::vert: return Ressource::plante;
        case Couleur::bleu: return Ressource::animal;
        case Couleur::violet: return Ressource::insecte;
        case Couleur::gris: throw ExceptionGrave("Une carte grise ne représente aucune ressource de Tybor.");
    }
    throw ExceptionGrave("Couleur de carte inconnue pour Tybor.");
}

void Tybor::ajouterRessource(Ressource ressource) {
    ++ressources[ressource];
}

void Tybor::ajouterPoints(Jeu& jeu, unsigned int points) {
    score += points;
    jeu.getPisteScore().ajouterPoints(&pion, static_cast<int>(points));
}

void Tybor::initialiser(Jeu& jeu) {
    ressources.clear();

    const unsigned int nombreCartes = strategie->getNbCartesDepart();
    std::unordered_set<Ressource> couleursPrises;
    std::vector<CarteRessource*> cartesInutilisees;

    while (!jeu.ressourcesVides()
           && couleursPrises.size() < nombreCartes) {
        CarteRessource* ressource = jeu.piocherRessource();
        if (ressource == nullptr) {
            continue;
        }

        Ressource symbole = ressourceDeCouleur(ressource->getCouleur());
        if (couleursPrises.find(symbole) == couleursPrises.end()) {
            ressource->Retourner();
            ajouterRessource(symbole);
            couleursPrises.insert(symbole);
        } else {
            cartesInutilisees.push_back(ressource);
        }
    }

    for (CarteRessource* carte : cartesInutilisees) {
        jeu.ajouterCarteRessource(carte);
    }
}

bool Tybor::possedeLesRessources(
    const std::unordered_map<Ressource, int>& exigences
) const {
    for (const auto& [ressource, quantite] : exigences) {
        auto it = ressources.find(ressource);
        unsigned int possedees = (it != ressources.end()) ? it->second : 0u;
        if (static_cast<int>(possedees) < quantite) {
            return false;
        }
    }
    return true;
}

bool Tybor::correspondObjet(const CarteObjectif& objectif,
                            const CarteDorure& dorure) const {
    for (Objet objet : objectif.getObjet()) {
        for (const Coin& coin : dorure.getCoinsRecto()) {
            if (coin.getEtat() != Etat::visible) continue;

            bool trouve = (objet == Objet::plume && coin.getSymbole() == Symbole::plume)
                       || (objet == Objet::encre && coin.getSymbole() == Symbole::encre)
                       || (objet == Objet::parchemin && coin.getSymbole() == Symbole::parchemin);
            if (trouve) return true;
        }
    }
    return false;
}

bool Tybor::correspondRessource(const CarteObjectif& objectif,
                                const CarteDorure& dorure) const {
    Ressource ressource = ressourceDeCouleur(dorure.getCouleur());
    for (Ressource exigence : objectif.getRessource()) {
        if (exigence == ressource) return true;
    }
    return false;
}

bool Tybor::correspondSchema(const CarteObjectif& objectif,
                             const CarteDorure& dorure) const {
    const DefinitionSchema* definition = obtenirDefinitionSchema(objectif.getSchema());
    if (definition == nullptr) return false;

    std::unordered_map<Couleur, unsigned int> occurrences;
    for (const PartieSchema& partie : definition->parties) {
        ++occurrences[partie.couleur];
    }

    unsigned int maximum = 0;
    for (const auto& [couleur, quantite] : occurrences) {
        if (quantite > maximum) maximum = quantite;
    }

    const auto it = occurrences.find(dorure.getCouleur());
    return it != occurrences.end() && it->second == maximum;
}

bool Tybor::correspondAUnObjectifCommun(
    const Jeu& jeu,
    const CarteDorure& dorure
) const {
    for (unsigned int i = 0; i < jeu.getNbObjectifsCommuns(); ++i) {
        const CarteObjectif* objectif = jeu.getObjectifCommun(i);
        if (objectif == nullptr) continue;

        switch (objectif->getCondition()) {
            case Condition::objet:
                if (correspondObjet(*objectif, dorure)) return true;
                break;
            case Condition::ressource:
                if (correspondRessource(*objectif, dorure)) return true;
                break;
            case Condition::schema:
                if (correspondSchema(*objectif, dorure)) return true;
                break;
        }
    }
    return false;
}

void Tybor::jouerTour(Jeu& jeu) {
    std::cout << "\n=== Tour de Tybor Kwelein (Stratégie "
              << strategie->getNom() << ") ===\n";
    strategie->executerTour(*this, jeu);
    afficherRessources(std::cout);
}

void Tybor::afficherRessources(std::ostream& sortie) const {
    sortie << "  Ressources de Tybor : ";
    bool vide = true;
    for (const auto& [ressource, quantite] : ressources) {
        if (vide) vide = false;
        else sortie << ", ";
        sortie << quantite << " " << ressource;
    }
    if (vide) sortie << "aucune";
    sortie << "\n";
}
