#include "Controleur.h"
#include <limits>

namespace {
    int lireEntier(const std::string& message) {
        int valeur = 0;
        while (true) {
            std::cout << message;
            if (std::cin >> valeur) {
                return valeur;
            }
            std::cout << "Entrée invalide. Veuillez saisir un entier." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    void lireDeuxEntiers(const std::string& message, int& a, int& b) {
        while (true) {
            std::cout << message;
            if (std::cin >> a >> b) {
                return;
            }
            std::cout << "Coordonnées invalides. Veuillez saisir deux entiers (ex: 0 1)." << std::endl;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }


CouleurPion convertirCouleurVersPion(Couleur c) {
    switch (c) {
        case ROUGE:  return CouleurPion::Rouge;
        case VERT:   return CouleurPion::Vert;
        case BLEU:   return CouleurPion::Bleu;
        case VIOLET: return CouleurPion::Violet;
        default:     return CouleurPion::Rouge;
    }
}

void Controleur::afficherMain(const Joueur& joueur) const {
    std::cout << "\n=== MAIN DE " << joueur.getNom() << " ===\n";
    joueur.getMain().afficher(std::cout);
    std::cout << "===================================\n";
}



}

void Controleur::initialiserPartie() {
    if (jeu == nullptr) return;

    std::cout << "=== INITIALISATION DE CODEX NATURALIS ===" << std::endl;

    jeu->melangerPioches();

    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);
        pisteScore.ajouterPion(&j.getPion());

        try {
            if (!jeu->ressourcesVides()) {
                j.getMain().ajouter_carte_main(jeu->piocherRessource());
            }
            if (!jeu->ressourcesVides()) {
                j.getMain().ajouter_carte_main(jeu->piocherRessource());
            }
            if (!jeu->doruresVides()) {
                j.getMain().ajouter_carte_main(jeu->piocherDorure());
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Erreur lors de la distribution initiale : " << e.what() << std::endl;
        }
    }

    std::cout << "La partie est prête à démarrer !\n" << std::endl;
}

bool Controleur::actionPoserCarte(Joueur& joueur, int indexCarteMain, int x, int y, bool recto) {
    if (jeu == nullptr) return false;

    Main& mainJoueur = joueur.getMain();

    if (indexCarteMain < 0 || indexCarteMain >= mainJoueur.getNbCarte()) {
        std::cout << "Indice de carte invalide." << std::endl;
        return false;
    }

    Carte* carte = mainJoueur.getCarteMain()[indexCarteMain];
    CarteCoins* carteCoins = dynamic_cast<CarteCoins*>(carte);

    if (!carteCoins) {
        std::cout << "Cette carte ne peut pas être posée sur le plateau." << std::endl;
        return false;
    }

    if (carteCoins->getRecto() != recto) {
        carteCoins->Retourner();
    }

    // poserCarte renvoie >= 0 si la pose est valide (nombre de points gagnés), -1 sinon
    int pointsGagnes = joueur.getPlateau().poserCarte(carteCoins, x, y);

    if (pointsGagnes >= 0) {
        mainJoueur.retirer_carte_main(indexCarteMain);
        joueur.majScore(pointsGagnes);

        if (pointsGagnes > 0) {
            pisteScore.ajouterPoints(&joueur.getPion(), pointsGagnes);
        }

        jeu->verifierDeclenchementFin();

        std::cout << "Carte posée en (" << x << ", " << y << ") [+" << pointsGagnes << " pts]." << std::endl;
        if (jeu->estDernierTour() || pisteScore.estFinDePartie()) {
            std::cout << "(!) Le seuil de 20 points est atteint : c'est le dernier tour de table !" << std::endl;
        }
        return true;
    }

    std::cout << "Placement impossible à ces coordonnées." << std::endl;
    return false;
}

bool Controleur::actionPiocher(Joueur& joueur, int choixPioche) {
    if (jeu == nullptr) return false;

    Carte* nouvelleCarte = nullptr;

    if (choixPioche == 1 && !jeu->ressourcesVides()) {
        nouvelleCarte = jeu->piocherRessource();
    }
    else if (choixPioche == 2 && !jeu->doruresVides()) {
        nouvelleCarte = jeu->piocherDorure();
    }
    else {
        std::cout << "Choix de pioche invalide ou pioche vide." << std::endl;
        return false;
    }

    if (nouvelleCarte != nullptr) {
        joueur.getMain().ajouter_carte_main(nouvelleCarte);
        return true;
    }

    return false;
}

bool Controleur::jouerTour(Joueur& joueurActuel) {
    std::cout << "\n----------------------------------------" << std::endl;
    std::cout << "Tour de : " << joueurActuel.getNom()
        << " (Score : " << joueurActuel.getScore() << " pts)" << std::endl;

    bool cartePosee = false;
    while (!cartePosee) {
        Main& mainJoueur = joueurActuel.getMain();
        std::cout << "Cartes en main :" << std::endl;
        for (int k = 0; k < mainJoueur.getNbCarte(); ++k) {
            Carte* c = mainJoueur.getCarteMain()[k];
            if (c == nullptr) {
                std::cout << "  [" << k << "] Vide" << std::endl;
                continue;
            }
            std::cout << "  [" << k << "] Carte #" << c->getId();
            if (const auto* cc = dynamic_cast<const CarteCoins*>(c)) {
                std::cout << (cc->getRecto() ? " (Recto)" : " (Verso)");
            }
            std::cout << std::endl;
        }

        int maxIdx = mainJoueur.getNbCarte() - 1;
        int indexMain = lireEntier("Choisir l'index de la carte dans la main (0 à " + std::to_string(maxIdx) + ") : ");

        int x = 0, y = 0;
        lireDeuxEntiers("Entrer les coordonnées (x y) : ", x, y);

        int faceChoice = lireEntier("Face (1 = Recto, 0 = Verso) : ");

        cartePosee = actionPoserCarte(joueurActuel, indexMain, x, y, (faceChoice == 1));
    }

    // Si les deux pioches sont vides, on ne force pas un tirage impossible
    if (!jeu->ressourcesVides() || !jeu->doruresVides()) {
        bool piocheReussie = false;
        while (!piocheReussie) {
            int choixPioche = lireEntier("Piocher une carte : 1 = Pioche Ressource, 2 = Pioche Dorure : ");
            piocheReussie = actionPiocher(joueurActuel, choixPioche);
        }
    }

    return true;
}

void Controleur::lancerBoucleDeJeu() {
    if (jeu == nullptr) return;

    initialiserPartie();

    while (!jeu->estTerminee()) {
        Joueur& joueurCourant = jeu->getJoueurCourant();
        jouerTour(joueurCourant);

        if (!jeu->estTerminee()) {
            jeu->changerJoueurCourant();
        }
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "FIN DE LA PARTIE ! CALCUL DES SCORES..." << std::endl;
    calculerScoresFinaux();
    afficherGagnant();
}

void Controleur::calculerScoresFinaux() {
    if (jeu == nullptr) return;

    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);
        std::cout << "Score final de " << j.getNom() << " : " << j.calculScoreFinal() << " pts" << std::endl;
    }
}

void Controleur::afficherGagnant() {
    if (jeu == nullptr || jeu->getNbJoueurs() == 0) return;

    int meilleurScore = jeu->getJoueur(0).calculScoreFinal();
    for (unsigned int i = 1; i < jeu->getNbJoueurs(); ++i) {
        int s = jeu->getJoueur(i).calculScoreFinal();
        if (s > meilleurScore) {
            meilleurScore = s;
        }
    }

    std::cout << "=== GAGNANT(S) ===" << std::endl;
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);
        if (j.calculScoreFinal() == meilleurScore) {
            std::cout << "- " << j.getNom() << " avec " << meilleurScore << " points !" << std::endl;
        }
    }
}
