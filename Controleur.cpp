#include "Controleur.h"
#include <limits>
#include <cctype>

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

    int lireEntierBorne(const std::string& message, int min, int max) {
        while (true) {
            int valeur = lireEntier(message);
            if (valeur >= min && valeur <= max) {
                return valeur;
            }
            std::cout << "Valeur hors limites. Veuillez saisir un entier entre "
                      << min << " et " << max << "." << std::endl;
        }
    }

    // pour savoir si on la veut recto ou verso
    bool lireFaceRecto(const std::string& message) {
        int choix = lireEntierBorne(message + " (1 = Recto, 0 = Verso) : ", 0, 1);
        return choix == 1;
    }

    // Valider ou Invalider
    bool lireConfirmation(const std::string& message) {
        std::string reponse;
        while (true) {
            std::cout << message << " (o/n) : ";
            if (std::cin >> reponse) {
                char c = static_cast<char>(std::tolower(static_cast<unsigned char>(reponse[0])));
                if (c == 'o') return true;
                if (c == 'n') return false;
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            std::cout << "Réponse invalide. Veuillez saisir 'o' (oui) ou 'n' (non)." << std::endl;
        }
    }   



}
void Controleur::afficherMain(const Joueur& joueur) const {
    std::cout << "\n=== MAIN DE " << joueur.getNom() << " ===\n";
    joueur.getMain().afficher(std::cout);
    std::cout << "===================================\n";
}

void Controleur::afficherPlateau(const Joueur& joueur) const {
    std::cout << "\n=== PLATEAU DE " << joueur.getNom() << " ===\n";
    joueur.getPlateau().afficher(std::cout);
    std::cout << "===================================\n";
}

void Controleur::afficherEtatGlobal() const {
    if (jeu == nullptr) return;

    std::cout << "\n================ ETAT DE LA PARTIE ================\n";

    // 1. Piste de score (méthode déjà définie dans PisteScore.h)
    pisteScore.afficher(std::cout);

    // 2. Liste des joueurs avec score, couleur de pion et taille de main
    const Joueur& courant = jeu->getJoueurCourant();
    std::cout << "\nJoueurs :\n";
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        const Joueur& j = jeu->getJoueur(i);
        bool estCourant = (&j == &courant);
        std::cout << (estCourant ? " -> " : "    ")
                  << j.getNom()
                  << " [" << j.getPion().getCouleurString() << "]"
                  << " | Score : " << j.getScore() << " pts"
                  << " | Main : " << j.getMain().getNbCarte() << " carte(s)\n";
    }

    // 3. État des pioches
    std::cout << "\nPioches :\n";
    std::cout << "  - Ressource : " << (jeu->ressourcesVides() ? "VIDE" : "Disponible") << "\n";
    std::cout << "  - Dorure    : " << (jeu->doruresVides() ? "VIDE" : "Disponible") << "\n";

    // 4. Alerte de dernier tour
    if (jeu->estDernierTour() || pisteScore.estFinDePartie()) {
        std::cout << "\n(!) DERNIER TOUR EN COURS (!)\n";
    }

    std::cout << "===================================================\n";
}


void Controleur::afficherMenuTour(const Joueur& joueur) const {
    std::cout << "\n--- Tour de " << joueur.getNom()
              << " (" << joueur.getScore() << " pts) ---\n"
              << "  1. Afficher mon plateau\n"
              << "  2. Afficher ma main et mes objectifs\n"
              << "  3. Afficher l'état global (piste de score & pioches)\n"
              << "  4. Consulter le plateau d'un autre joueur\n"
              << "  5. Poser une carte\n";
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
