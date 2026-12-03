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
}

Controleur::Controleur(Jeu* j) : jeu(j) {
    if (jeu == nullptr) {
        throw ExceptionGrave("Controleur initialisé avec un pointeur Jeu nul");
    }
}

void Controleur::afficherEtatTour(const Joueur& joueurActuel) const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "Tour de : " << joueurActuel.getNom()
        << " (ID #" << joueurActuel.getId()
        << " | Score : " << joueurActuel.getScore() << " pts)" << std::endl;

    jeu->getPisteScore().afficher(std::cout);

    std::cout << "--- Plateau de " << joueurActuel.getNom() << " ---" << std::endl;
    joueurActuel.getPlateau().afficher(std::cout);

    if (jeu->getNbObjectifsCommuns() > 0) {
        std::cout << "--- Objectifs communs ---" << std::endl;
        for (unsigned int i = 0; i < jeu->getNbObjectifsCommuns(); ++i) {
            CarteObjectif* obj = jeu->getObjectifCommun(i);
            if (obj != nullptr) {
                obj->afficher(-1, std::cout);
            }
        }
    }
}

void Controleur::initialiserPartie() {
    std::cout << "Lancement de la partie..." << std::endl;
    std::cout << "=== INITIALISATION DE CODEX NATURALIS ===" << std::endl;

    jeu->melangerPioches();

    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);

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

            if (jeu->getNbObjectifsCommuns() > 0) {
                CarteObjectif* objCommun = jeu->getObjectifCommun(0);
                if (objCommun != nullptr) {
                    j.getMain().ajouter_carte_objectif_commun(objCommun);
                }
            }
        }
        catch (const ExceptionGrave&) {
            throw;
        }
        catch (const Exception& e) {
            throw ExceptionGrave("Erreur lors de la distribution initiale : " + e.getMessage());
        }
    }

    std::cout << "La partie est prête à démarrer !\n" << std::endl;
}

bool Controleur::actionPoserCarte(unsigned int indexJoueur, int indexCarteMain, int x, int y, bool recto) {
    Joueur& joueur = jeu->getJoueur(indexJoueur);
    Main& mainJoueur = joueur.getMain();

    if (indexCarteMain < 0 || indexCarteMain >= mainJoueur.getNbCarte()) {
        throw ExceptionRetry("Indice de carte invalide.");
    }

    Carte* carte = mainJoueur.getCarteMain()[indexCarteMain];
    CarteCoins* carteCoins = dynamic_cast<CarteCoins*>(carte);

    if (!carteCoins) {
        throw ExceptionRetry("Cette carte ne peut pas être posée sur le plateau.");
    }

    if (carteCoins->getRecto() != recto) {
        carteCoins->Retourner();
    }

    int pointsGagnes = joueur.getPlateau().poserCarte(carteCoins, x, y);

    if (pointsGagnes < 0) {
        throw ExceptionRetry("Placement impossible à ces coordonnées (vérifiez les coins visibles ou les conditions).");
    }

    mainJoueur.retirer_carte_main(indexCarteMain);
    jeu->attribuerPoints(indexJoueur, pointsGagnes);

    std::cout << "Carte posée en (" << x << ", " << y << ") [+" << pointsGagnes << " pts]." << std::endl;
    if (jeu->estDernierTour() || jeu->getPisteScore().estFinDePartie()) {
        std::cout << "(!) Le seuil de 20 points est atteint : c'est le dernier tour de table !" << std::endl;
    }
    return true;
}

bool Controleur::actionPiocher(unsigned int indexJoueur, int choixPioche) {
    Joueur& joueur = jeu->getJoueur(indexJoueur);
    Carte* nouvelleCarte = nullptr;

    if (choixPioche == 1 && !jeu->ressourcesVides()) {
        nouvelleCarte = jeu->piocherRessource();
    }
    else if (choixPioche == 2 && !jeu->doruresVides()) {
        nouvelleCarte = jeu->piocherDorure();
    }
    else {
        throw ExceptionRetry("Choix de pioche invalide ou pioche vide.");
    }

    if (nouvelleCarte == nullptr) {
        throw ExceptionGrave("La pioche a retourné une carte nulle alors qu'elle n'était pas vide.");
    }

    try {
        joueur.getMain().ajouter_carte_main(nouvelleCarte);
        return true;
    }
    catch (const ExceptionRetry&) {
        throw;
    }
    catch (const Exception& e) {
        throw ExceptionRetry("Impossible d'ajouter la carte à la main : " + e.getMessage());
    }
}

bool Controleur::jouerTour(unsigned int indexJoueur) {
    Joueur& joueurActuel = jeu->getJoueur(indexJoueur);
    afficherEtatTour(joueurActuel);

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

        try {
            cartePosee = actionPoserCarte(indexJoueur, indexMain, x, y, (faceChoice == 1));
        }
        catch (const ExceptionRetry& e) {
            std::cout << e.getMessage() << std::endl;
        }
    }

    if (!jeu->ressourcesVides() || !jeu->doruresVides()) {
        bool piocheReussie = false;
        while (!piocheReussie) {
            int choixPioche = lireEntier("Piocher une carte : 1 = Pioche Ressource, 2 = Pioche Dorure : ");
            try {
                piocheReussie = actionPiocher(indexJoueur, choixPioche);
            }
            catch (const ExceptionRetry& e) {
                std::cout << e.getMessage() << std::endl;
            }
        }
    }

    return true;
}

void Controleur::lancerBoucleDeJeu() {
    try {
        initialiserPartie();

        while (!jeu->estTerminee()) {
            jouerTour(jeu->getIndexJoueurCourant());

            if (!jeu->estTerminee()) {
                jeu->changerJoueurCourant();
            }
        }

        std::cout << "\n========================================" << std::endl;
        std::cout << "FIN DE LA PARTIE ! CALCUL DES SCORES..." << std::endl;
        calculerScoresFinaux();
        afficherGagnant();
    }
    catch (const ExceptionGrave& e) {
        std::cerr << e.getMessage() << std::endl;
        throw;
    }
}

void Controleur::calculerScoresFinaux() const {
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);
        std::cout << "Score final de " << j.getNom() << " : " << j.calculScoreFinal() << " pts" << std::endl;
    }
}

void Controleur::afficherGagnant() const {
    if (jeu->getNbJoueurs() == 0) return;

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