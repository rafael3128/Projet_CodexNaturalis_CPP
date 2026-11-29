0#include "Controleur.h"

void Controleur::initialiserPartie() {
    std::cout << "=== INITIALISATION DE CODEX NATURALIS ===" << std::endl;

    // Initialisation des mains des joueurs (distribution des cartes de départ)
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueurCourant();

        // Distribution initiale de 3 cartes dans la main du joueur
        // (2 Ressources + 1 Dorure par exemple selon les pioches du jeu)
        try {
            j.getMain()->ajouter_carte_main(jeu->piocherRessource());
            j.getMain()->ajouter_carte_main(jeu->piocherRessource());
            j.getMain()->ajouter_carte_main(jeu->piocherDorure());
        }
        catch (const std::exception& e) {
            std::cerr << "Erreur lors de la distribution initiale : " << e.what() << std::endl;
        }

        jeu->changerJoueurCourant();
    }
    std::cout << "La partie est prête à démarrer !\n" << std::endl;
}

bool Controleur::actionPoserCarte(Joueur& joueur, int indexCarteMain, int x, int y, bool recto) {
    Main* mainJoueur = joueur.getMain();

    if (indexCarteMain < 0 || indexCarteMain >= mainJoueur->getNbCarte()) {
        std::cout << "Indice de carte invalide." << std::endl;
        return false;
    }

    // Récupération de la carte sans la retirer tout de suite de la main
    Carte* carte = mainJoueur->getCarteMain()[indexCarteMain];
    CarteCoins* carteCoins = dynamic_cast<CarteCoins*>(carte);

    if (!carteCoins) {
        std::cout << "Cette carte ne peut pas être posée sur le plateau." << std::endl;
        return false;
    }

    // Définition de l'orientation (recto / verso)
    if (carteCoins->getRecto() != recto) {
        carteCoins->Retourner();
    }

    // Tentative de placement sur le plateau du joueur
    bool succes = joueur.getPlateau()->poserCarte(carteCoins, x, y);

    if (succes) {
        // La carte est posée, on la retire de la main
        mainJoueur->retirer_carte_main(indexCarteMain);
        std::cout << "Carte posée avec succès en (" << x << ", " << y << ")." << std::endl;
        return true;
    }
    else {
        std::cout << "Placement impossible à ces coordonnées." << std::endl;
        return false;
    }
}

bool Controleur::actionPiocher(Joueur& joueur, int choixPioche) {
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
        joueur.getMain()->ajouter_carte_main(nouvelleCarte);
        return true;
    }

    return false;
}

bool Controleur::jouerTour(Joueur& joueurActuel) {
    std::cout << "\n----------------------------------------" << std::endl;
    std::cout << "Tour de : " << joueurActuel.getNom() << " (Score : " << joueurActuel.getScore() << " pts)" << std::endl;

    // 1. Demander et effectuer le placement d'une carte
    bool cartePosee = false;
    while (!cartePosee) {
        int indexMain, x, y, faceChoice;
        std::cout << "Choisir l'index de la carte dans la main (0 à "
            << joueurActuel.getMain()->getNbCarte() - 1 << ") : ";
        std::cin >> indexMain;

        std::cout << "Entrer les coordonnées (x y) : ";
        std::cin >> x >> y;

        std::cout << "Face (1 = Recto, 0 = Verso) : ";
        std::cin >> faceChoice;

        cartePosee = actionPoserCarte(joueurActuel, indexMain, x, y, (faceChoice == 1));
    }

    // 2. Demander la pioche d'une nouvelle carte
    bool piocheReussie = false;
    while (!piocheReussie) {
        int choixPioche;
        std::cout << "Piocher une carte : 1 = Pioche Ressource, 2 = Pioche Dorure : ";
        std::cin >> choixPioche;

        piocheReussie = actionPiocher(joueurActuel, choixPioche);
    }

    return true;
}

void Controleur::lancerBoucleDeJeu() {
    initialiserPartie();

    // Boucle de jeu principale jusqu'à la condition d'arrêt
    while (!jeu->estTerminee()) {
        Joueur& joueurCourant = jeu->getJoueurCourant();

        jouerTour(joueurCourant);

        // Passage au joueur suivant
        jeu->changerJoueurCourant();
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "FIN DE LA PARTIE ! CALCUL DES SCORES..." << std::endl;
    calculerScoresFinaux();
    afficherGagnant();
}

void Controleur::calculerScoresFinaux() {
    // WIP : Évaluation des cartes objectifs pour chaque joueur
}

void Controleur::afficherGagnant() {
    // Affichage du joueur avec le score le plus élevé
}
