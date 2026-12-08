#include "Tybor.h"
#include "Jeu.h"
#include <iostream>
#include <unordered_set>
#include <vector>

Tybor::Tybor(NiveauTybor niveau)
    : pion(CouleurPion::Violet), niveau(niveau) {
    if (niveau == NiveauTybor::Difficile) {
        pion.avancer(4);
    }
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
    jeu.getPisteScore().ajouterPoints(&pion, points);
}

void Tybor::initialiser(Jeu& jeu) {
    ressources.clear();

    const unsigned int nombreCartes =
        niveau == NiveauTybor::Facile ? 2u : 4u;
    std::unordered_set<Ressource> couleursPrises;
    std::vector<Carte*> cartesInutilisees;

    while (!jeu.ressourcesVides()
           && couleursPrises.size() < nombreCartes) {
        Carte* carte = jeu.piocherRessource();
        CarteRessource* ressource = dynamic_cast<CarteRessource*>(carte);

        if (ressource == nullptr) {
            if (carte != nullptr) cartesInutilisees.push_back(carte);
            continue;
        }

        Ressource symbole = ressourceDeCouleur(ressource->getCouleur());
        if (couleursPrises.find(symbole) == couleursPrises.end()) {
            ressource->Retourner();
            ajouterRessource(symbole);
            couleursPrises.insert(symbole);
        } else {
            cartesInutilisees.push_back(carte);
        }
    }

    for (Carte* carte : cartesInutilisees) {
        jeu.ajouterCarteRessource(carte);
    }
}

bool Tybor::possedeLesRessources(
    const std::unordered_map<Ressource, int>& exigences
) const {
    for (const auto& [ressource, quantite] : exigences) {
        const auto it = ressources.find(ressource);
        if (it == ressources.end() || it->second < static_cast<unsigned int>(quantite)) {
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
    std::cout << "\n=== Tour de Tybor Kwelein ===\n";

    // Chaque colonne est traitée une fois : une carte visible de gauche,
    // puis une carte visible de droite.
    for (unsigned int colonne = 0; colonne < 2; ++colonne) {
        CarteDorure* dorure = dynamic_cast<CarteDorure*>(jeu.getDorureVisible(colonne));

        if (dorure != nullptr && possedeLesRessources(dorure->getConditionPlacement())) {
            std::cout << "  Colonne " << (colonne + 1)
                      << ": Tybor défausse une carte dorure et gagne "
                      << dorure->getScore() << " points.\n";
            ajouterPoints(jeu, dorure->getScore());
            jeu.prendreDorureVisible(colonne);
            jeu.verifierDeclenchementFin();
            continue;
        }

        if (dorure != nullptr
            && (dorure->getScore() == 5
                || correspondAUnObjectifCommun(jeu, *dorure))) {
            dorure->Retourner();
            Ressource ressource = ressourceDeCouleur(dorure->getCouleur());
            ajouterRessource(ressource);
            std::cout << "  Colonne " << (colonne + 1)
                      << ": Tybor prend une carte dorure face verso ("
                      << ressource << ").\n";
            jeu.prendreDorureVisible(colonne);
            continue;
        }

        CarteRessource* ressource =
            dynamic_cast<CarteRessource*>(jeu.getRessourceVisible(colonne));

        if (ressource != nullptr) {
            ressource->Retourner();
            Ressource symbole = ressourceDeCouleur(ressource->getCouleur());
            ajouterRessource(symbole);
            std::cout << "  Colonne " << (colonne + 1)
                      << ": Tybor prend une carte ressource face verso ("
                      << symbole << ").\n";
            jeu.prendreRessourceVisible(colonne);
        }
    }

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
    sortie << " | Score : " << score << "\n";
}
