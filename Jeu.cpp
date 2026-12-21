#include "Jeu.h"
#include "exception.h"

namespace {
    template <typename T>
    T* prendreVisible(std::array<T*, 2>& visibles, Pioche<T>& pioche, unsigned int idx) {
        if (idx >= visibles.size()) {
            throw ExceptionGrave("Index de carte visible hors limites.");
        }
        if (visibles[idx] == nullptr) return nullptr;
        T* prise = visibles[idx];
        visibles[idx] = pioche.estVide() ? nullptr : pioche.piocher();
        return prise;
    }
}

void Jeu::validerIndexJoueur(unsigned int index) const {
    if (joueurs == nullptr || index >= nbJoueurs || joueurs[index] == nullptr) {
        throw ExceptionGrave("Index de joueur invalide ou joueur non initialisé dans Jeu");
    }
}

Jeu::Jeu(Joueur** j,
         unsigned int nb,
         unsigned int jc,
         CarteObjectif** objCommuns,
         unsigned int nbObj)
    : joueurs(j),
      nbJoueurs(nb),
      piocheRessource(40),
      piocheDorure(40),
      piocheObjectif(16),
      pisteScore(),
      joueurCourant(jc),
      objectifsCommuns(objCommuns),
      nbObjectifsCommuns(nbObj) {
    if (joueurs == nullptr || nbJoueurs == 0) {
        throw ExceptionGrave("Impossible d'initialiser Jeu sans joueurs valides");
    }
    if (joueurCourant >= nbJoueurs) {
        throw ExceptionGrave("Indice du joueur courant hors limites");
    }

    for (unsigned int i = 0; i < nbJoueurs; ++i) {
        if (joueurs[i] == nullptr) {
            throw ExceptionGrave("Un des pointeurs de joueur passé à Jeu est nul");
        }
        pisteScore.ajouterPion(&joueurs[i]->getPion());
    }

    if (nbObjectifsCommuns > 0 && objectifsCommuns == nullptr) {
        throw ExceptionGrave("Tableau d'objectifs communs nul alors que nbObj > 0");
    }
    for (unsigned int i = 0; i < nbObjectifsCommuns; ++i) {
        if (objectifsCommuns[i] == nullptr) {
            throw ExceptionGrave("Un des objectifs communs passé à Jeu est nul");
        }
    }
}

Joueur& Jeu::getJoueurCourant() {
    validerIndexJoueur(joueurCourant);
    return *joueurs[joueurCourant];
}

const Joueur& Jeu::getJoueurCourant() const {
    validerIndexJoueur(joueurCourant);
    return *joueurs[joueurCourant];
}

Joueur& Jeu::getJoueur(unsigned int index) {
    validerIndexJoueur(index);
    return *joueurs[index];
}

const Joueur& Jeu::getJoueur(unsigned int index) const {
    validerIndexJoueur(index);
    return *joueurs[index];
}

CarteObjectif* Jeu::getObjectifCommun(unsigned int index) const {
    if (objectifsCommuns == nullptr || index >= nbObjectifsCommuns) {
        throw ExceptionGrave("Index d'objectif commun invalide");
    }
    return objectifsCommuns[index];
}

// Source unique de vérité pour l'attribution de points en cours de partie
void Jeu::attribuerPoints(unsigned int indexJoueur, int points) {
    validerIndexJoueur(indexJoueur);
    if (points < 0) {
        throw ExceptionGrave("Impossible d'attribuer un nombre de points négatif.");
    }
    if (points == 0) return;

    Joueur& joueur = *joueurs[indexJoueur];
    joueur.majScore(points);

    Pion* pion = pisteScore.retrouverPion(joueur.getPion().getCouleur());
    if (pion == nullptr) {
        throw ExceptionGrave("Pion introuvable sur la piste de score pour le joueur");
    }
    pisteScore.ajouterPoints(pion, points);
    verifierDeclenchementFin();
}

// Déclenche le dernier tour si un joueur atteint >= 20 points
void Jeu::verifierDeclenchementFin(bool declencheParTybor) {
    if (!dernierTourActif && pisteScore.estFinDePartie()) {
        dernierTourActif = true;
        if (declencheParTybor) {
            toursRestantsDernierTour = nbJoueurs;
        } else {
            toursRestantsDernierTour = (nbJoueurs > 0) ? (nbJoueurs - 1) : 0;
        }
    }
}

bool Jeu::estDernierTour() const {
    return dernierTourActif && !dernierTourAcheve;
}

void Jeu::notifierFinTourJoueur() {
    if (dernierTourActif && !dernierTourAcheve) {
        if (toursRestantsDernierTour == 0) {
            dernierTourAcheve = true;
        }
        else {
            --toursRestantsDernierTour;
        }
    }
}

Joueur& Jeu::changerJoueurCourant() {
    notifierFinTourJoueur();
    joueurCourant = (joueurCourant + 1) % nbJoueurs;
    return getJoueurCourant();
}

CarteRessource* Jeu::piocherRessource() {
    return piocheRessource.piocher();
}

CarteDorure* Jeu::piocherDorure() {
    return piocheDorure.piocher();
}

bool Jeu::ressourcesVides() const {
    return piocheRessource.estVide();
}

bool Jeu::doruresVides() const {
    return piocheDorure.estVide();
}

// Retourne les 2 premières cartes de chaque pioche face visible en début de partie
void Jeu::initialiserCartesVisibles() {
    for (unsigned int i = 0; i < 2; ++i) {
        if (!piocheRessource.estVide()) ressourcesVisibles[i] = piocheRessource.piocher();
        if (!piocheDorure.estVide())    doruresVisibles[i] = piocheDorure.piocher();
    }
}

CarteRessource* Jeu::getRessourceVisible(unsigned int idx) const {
    if (idx >= ressourcesVisibles.size()) {
        throw ExceptionGrave("Index de carte ressource visible hors limites.");
    }
    return ressourcesVisibles[idx];
}

CarteDorure* Jeu::getDorureVisible(unsigned int idx) const {
    if (idx >= doruresVisibles.size()) {
        throw ExceptionGrave("Index de carte dorure visible hors limites.");
    }
    return doruresVisibles[idx];
}

const CarteRessource* Jeu::getSommetPiocheRessource() const {
    return piocheRessource.voirSommet();
}

const CarteDorure* Jeu::getSommetPiocheDorure() const {
    return piocheDorure.voirSommet();
}

unsigned int Jeu::getNbCartesRessource() const {
    return piocheRessource.getNbCartes();
}

unsigned int Jeu::getNbCartesDorure() const {
    return piocheDorure.getNbCartes();
}

// Prend une carte visible et la remplace automatiquement par le dessus de sa pioche
CarteRessource* Jeu::prendreRessourceVisible(unsigned int idx) {
    return prendreVisible(ressourcesVisibles, piocheRessource, idx);
}

CarteDorure* Jeu::prendreDorureVisible(unsigned int idx) {
    return prendreVisible(doruresVisibles, piocheDorure, idx);
}

bool Jeu::aucuneCarteAPiocher() const {
    return ressourcesVides() && doruresVides()
        && ressourcesVisibles[0] == nullptr && ressourcesVisibles[1] == nullptr
        && doruresVisibles[0] == nullptr && doruresVisibles[1] == nullptr;
}

bool Jeu::ajouterCarteRessource(CarteRessource* c) {
    return piocheRessource.ajouterCarte(c);
}

bool Jeu::ajouterCarteDorure(CarteDorure* c) {
    return piocheDorure.ajouterCarte(c);
}

CarteObjectif* Jeu::piocherObjectif() {
    return piocheObjectif.piocher();
}

bool Jeu::objectifsVides() const {
    return piocheObjectif.estVide();
}

bool Jeu::ajouterCarteObjectif(CarteObjectif* c) {
    return piocheObjectif.ajouterCarte(c);
}

void Jeu::melangerPioches() {
    piocheRessource.melanger();
    piocheDorure.melanger();
    piocheObjectif.melanger();
}

bool Jeu::estTerminee() const {
    return dernierTourAcheve || aucuneCarteAPiocher();
}
