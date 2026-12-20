#include "Controleur.h"
#include <algorithm>
#include <cctype>
#include <limits>
#include <random>
#include <unordered_set>

namespace {
    void effacerConsole() {
        std::cout << "\033[2J\033[H" << std::flush;
    }

    void attendreEntree(const std::string& message = "\nAppuyez sur Entrée pour continuer...") {
        std::cout << message << std::flush;
        std::string dummy;
        std::getline(std::cin, dummy);
    }

    int lireEntier(const std::string& message) {
        int valeur = 0;
        while (true) {
            std::cout << message;
            if (std::cin >> valeur) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
                if (c == 'o'){
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return true;
                } 
                if (c == 'n'){
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return false; 
                } 
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            std::cout << "Réponse invalide. Veuillez saisir 'o' (oui) ou 'n' (non)." << std::endl;
        }
    }  
    
    std::string lireNomNonVide(const std::string& message) {
        std::string nom;
        while (true) {
            std::cout << message;
            if (std::getline(std::cin >> std::ws, nom) && !nom.empty()) {
                return nom;
            }
            std::cout << "Le nom ne peut pas être vide." << std::endl;
        }
    }

    std::string nomCouleurPion(CouleurPion c) {
        switch (c) {
            case CouleurPion::Rouge:  return "Rouge";
            case CouleurPion::Bleu:   return "Bleu";
            case CouleurPion::Vert:   return "Vert";
            case CouleurPion::Violet: return "Violet";
        }
        return "Inconnu";
    }

}

void Controleur::demanderEtPoserCarteDepart(Joueur& joueur, CarteDepart* carteDepart) {
    if (carteDepart == nullptr) {
        throw ExceptionGrave("Carte de départ nulle pour le joueur " + joueur.getNom());
    }

    effacerConsole();
    std::cout << "=== CARTE DE DÉPART DE " << joueur.getNom()
              << " (Carte #" << carteDepart->getId() << ") ===\n\n";

    if (!carteDepart->getRecto()) {
        carteDepart->Retourner();
    }

    std::cout << "Face RECTO (1) :\n";
    for (int ligne = 0; ligne < 3; ++ligne) {
        std::cout << "  ";
        carteDepart->afficher(ligne, std::cout);
        std::cout << '\n';
    }

    carteDepart->Retourner();
    std::cout << "\nFace VERSO (0) :\n";
    for (int ligne = 0; ligne < 3; ++ligne) {
        std::cout << "  ";
        carteDepart->afficher(ligne, std::cout);
        std::cout << '\n';
    }
    carteDepart->Retourner(); // Remet sur Recto par défaut

    bool recto = lireFaceRecto("\nSur quelle face voulez-vous poser votre carte de départ ?");
    if (!recto) {
        carteDepart->Retourner();
    }

    joueur.getPlateau().poserCarte(carteDepart, 0, 0);
    std::cout << "Carte de départ posée en (0, 0) côté " << (recto ? "Recto" : "Verso") << " !\n";
    attendreEntree("Appuyez sur Entrée pour continuer...");
}

void Controleur::demanderEtChoisirObjectifSecret(Joueur& joueur) {
    CarteObjectif* obj1 = jeu->piocherObjectif();
    CarteObjectif* obj2 = jeu->piocherObjectif();

    if (obj1 == nullptr || obj2 == nullptr) {
        throw ExceptionGrave("Pas assez de cartes objectifs dans la pioche pour les objectifs secrets.");
    }

    // Écran de transition pour ne pas montrer l'objectif secret aux autres joueurs
    effacerConsole();
    std::cout << "========================================\n";
    std::cout << "   Choix de l'objectif secret : " << joueur.getNom() << "\n";
    std::cout << "========================================\n";
    attendreEntree("Appuyez sur Entrée quand vous êtes seul devant l'écran...");

    effacerConsole();
    std::cout << "=== CHOIX DE L'OBJECTIF SECRET DE " << joueur.getNom() << " ===\n\n";

    std::cout << "[1] ";
    obj1->afficher(-1, std::cout);

    std::cout << "[2] ";
    obj2->afficher(-1, std::cout);

    int choix = lireEntierBorne("\nQuel objectif secret voulez-vous garder ? (1 ou 2) : ", 1, 2);

    CarteObjectif* objectifChoisi = (choix == 1) ? obj1 : obj2;
    joueur.getMain().ajouter_carte_objectif_secret(objectifChoisi);

    std::cout << "Objectif secret enregistré !\n";
    attendreEntree("Appuyez sur Entrée pour masquer votre objectif...");
    effacerConsole();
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
    jeu->getPisteScore().afficher(std::cout);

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
    afficherPioches();

    // 4. Alerte de dernier tour
    if (jeu->estDernierTour() || jeu->getPisteScore().estFinDePartie()) {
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
              << "  5. Poser une carte\n"
              << "  0. Quitter la partie\n";
}

void Controleur::actionConsulterPlateauAdverse() const {
    if (jeu == nullptr || jeu->getNbJoueurs() == 0) return;

    std::cout << "\nChoisissez le joueur dont vous voulez voir le plateau :\n";
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        const Joueur& j = jeu->getJoueur(i);
        std::cout << "  [" << i << "] " << j.getNom()
                  << " (" << j.getScore() << " pts)\n";
    }

    int indexChoisi = lireEntierBorne(
        "Numéro du joueur : ",
        0,
        static_cast<int>(jeu->getNbJoueurs()) - 1
    );

    afficherPlateau(jeu->getJoueur(static_cast<unsigned int>(indexChoisi)));
}

bool Controleur::demanderEtPoserCarte(unsigned int indexJoueur) {
    Joueur& joueur = jeu->getJoueur(indexJoueur);
    const Main& mainJoueur = joueur.getMain();

    if (mainJoueur.getNbCarte() == 0) {
        std::cout << "Vous n'avez aucune carte en main à poser.\n";
        return false;
    }
    afficherPlateau(joueur);
    afficherMain(joueur);

    int maxIdx = mainJoueur.getNbCarte() - 1;
    int indexMain = lireEntierBorne(
        "Choisir l'index de la carte dans la main (0 à " + std::to_string(maxIdx) + ") : ",
        0,
        maxIdx
    );

    int x = 0, y = 0;
    lireDeuxEntiers("Entrer les coordonnées (x y) : ", x, y);

    bool recto = lireFaceRecto("Choisissez la face de la carte");

    try {
        return actionPoserCarte(indexJoueur, indexMain, x, y, recto);
    }
    catch (const ExceptionRetry& e) {
        std::cout << e.getMessage() << std::endl;
        return false;
    }
}

bool Controleur::demanderEtPiocher(unsigned int indexJoueur) {
    if (jeu->aucuneCarteAPiocher()) {
        std::cout << "Plus aucune carte disponible à piocher.\n";
        return true;
    }

    std::cout << "\n=== PHASE DE PIOCHE ===\n";
    afficherPioches();

    int choixPioche = lireEntierBorne("\nVotre choix de pioche (1 à 6) : ", 1, 6);

    try {
        return actionPiocher(indexJoueur, choixPioche);
    }
    catch (const ExceptionRetry& e) {
        std::cout << e.getMessage() << std::endl;
        return false;
    }
}

std::vector<Joueur*> Controleur::configurerJoueurs(bool& modeSolo, NiveauTybor& niveau) {
    effacerConsole();
    std::cout << "=== CONFIGURATION DE LA PARTIE ===\n";

    int choixMode = lireEntierBorne("Mode de jeu (1 = Solo contre Tybor, 2 = Multijoueur) : ", 1, 2);
    modeSolo = (choixMode == 1);

    if (modeSolo) {
        int choixNiveau = lireEntierBorne(
            "Difficulté (1 = Facile, 2 = Normal, 3 = Difficile) : ", 1, 3);
        if (choixNiveau == 1) niveau = NiveauTybor::Facile;
        else if (choixNiveau == 3) niveau = NiveauTybor::Difficile;
        else niveau = NiveauTybor::Normal;
    }

    int nbJoueurs = modeSolo
        ? 1
        : lireEntierBorne("Nombre de joueurs (2 à 4) : ", 2, 4);

    std::vector<CouleurPion> couleursDisponibles = {
        CouleurPion::Rouge,
        CouleurPion::Bleu,
        CouleurPion::Vert,
        CouleurPion::Violet
    };

    std::vector<Joueur*> joueurs;
    joueurs.reserve(static_cast<std::size_t>(nbJoueurs));

    for (int i = 0; i < nbJoueurs; ++i) {
        std::cout << "\n--- Joueur " << (i + 1) << " ---\n";
        std::string nom = lireNomNonVide("Nom du joueur : ");

        CouleurPion couleurChoisie;
        if (couleursDisponibles.size() == 1) {
            couleurChoisie = couleursDisponibles[0];
            std::cout << "Couleur attribuée automatiquement : "
                      << nomCouleurPion(couleurChoisie) << "\n";
            couleursDisponibles.clear();
        } else {
            std::cout << "Couleurs disponibles :\n";
            for (std::size_t k = 0; k < couleursDisponibles.size(); ++k) {
                std::cout << "  " << (k + 1) << ". "
                          << nomCouleurPion(couleursDisponibles[k]) << "\n";
            }
            int choix = lireEntierBorne(
                "Choisissez votre couleur : ",
                1,
                static_cast<int>(couleursDisponibles.size())
            );
            couleurChoisie = couleursDisponibles[static_cast<std::size_t>(choix - 1)];
            couleursDisponibles.erase(couleursDisponibles.begin() + (choix - 1));
        }

        joueurs.push_back(new Joueur(static_cast<size_t>(i + 1), nom, couleurChoisie));
    }

    std::cout << "\nJoueurs enregistrés !\n";
    return joueurs;
}

void Controleur::afficherPioches() const {
    if (jeu == nullptr) return;

    auto afficherEmplacement = [](int num, const std::string& label, Carte* c) {
        std::cout << "[" << num << "] " << label;
        if (c == nullptr) {
            std::cout << " : (Vide)\n";
            return;
        }
        std::cout << " (Carte #" << c->getId() << ") :\n";
        for (int ligne = 0; ligne < 3; ++ligne) {
            std::cout << "    ";
            c->afficher(ligne, std::cout);
            std::cout << '\n';
        }
    };

    std::cout << "\n--- PIOCHE RESSOURCE ---\n";
    afficherEmplacement(1, "Ressource visible 1", jeu->getRessourceVisible(0));
    afficherEmplacement(2, "Ressource visible 2", jeu->getRessourceVisible(1));
    std::cout << "[3] Sommet de la pioche Ressource ("
              << jeu->getNbCartesRessource() << " carte(s) restante(s))\n";

    std::cout << "\n--- PIOCHE DORURE ---\n";
    afficherEmplacement(4, "Dorure visible 1", jeu->getDorureVisible(0));
    afficherEmplacement(5, "Dorure visible 2", jeu->getDorureVisible(1));
    std::cout << "[6] Sommet de la pioche Dorure ("
              << jeu->getNbCartesDorure() << " carte(s) restante(s))\n";
}

void Controleur::initialiserPartie() {
    std::cout << "Lancement de la partie..." << std::endl;
    std::cout << "=== INITIALISATION DE CODEX NATURALIS ===" << std::endl;

    jeu->melangerPioches();
    jeu->initialiserCartesVisibles();

    if (modeSolo && tybor != nullptr) {
        tybor->initialiser(*jeu);
        jeu->getPisteScore().ajouterPion(&tybor->getPion());
        std::cout << "Tybor Kwelein entre dans la partie.\n";
        tybor->afficherRessources(std::cout);
    }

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

            if (i < departs.size() && departs[i] != nullptr) {
                demanderEtPoserCarteDepart(j, departs[i]);
            }

            if (!jeu->objectifsVides()) {
                demanderEtChoisirObjectifSecret(j);
            }

            for (unsigned int k = 0; k < jeu->getNbObjectifsCommuns() && k < 2; ++k) {
                CarteObjectif* objCommun = jeu->getObjectifCommun(k);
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
    attendreEntree("Appuyez sur Entrée pour commencer la partie...");
}

bool Controleur::actionPoserCarte(unsigned int indexJoueur, int indexCarteMain, int x, int y, bool recto) {
    if (jeu == nullptr) {
        throw ExceptionGrave("Aucune partie en cours pour poser une carte.");
    }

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

    const bool etaitRecto = carteCoins->getRecto();
    if (etaitRecto != recto) {
        carteCoins->Retourner();
    }

    int pointsGagnes = 0;
    try {
        pointsGagnes = joueur.getPlateau().poserCarte(carteCoins, x, y);
    }
    catch (const ExceptionRetry&) {
        if (carteCoins->getRecto() != etaitRecto) {
            carteCoins->Retourner();
        }
        throw;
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
    if (jeu == nullptr) {
        throw ExceptionGrave("Aucune partie en cours pour piocher une carte.");
    }

    Joueur& joueur = jeu->getJoueur(indexJoueur);
    if (joueur.getMain().getNbCarte() >= joueur.getMain().getMaxCarte()) {
        throw ExceptionRetry("La main est déjà pleine, impossible de piocher.");
    }

    Carte* nouvelleCarte = nullptr;

    switch (choixPioche) {
        case 1: nouvelleCarte = jeu->prendreRessourceVisible(0); break;
        case 2: nouvelleCarte = jeu->prendreRessourceVisible(1); break;
        case 3: nouvelleCarte = jeu->piocherRessource();         break;
        case 4: nouvelleCarte = jeu->prendreDorureVisible(0);    break;
        case 5: nouvelleCarte = jeu->prendreDorureVisible(1);    break;
        case 6: nouvelleCarte = jeu->piocherDorure();            break;
        default:
            throw ExceptionRetry("Choix de pioche invalide (veuillez saisir entre 1 et 6).");
    }

    if (nouvelleCarte == nullptr) {
        throw ExceptionRetry("Cet emplacement ou cette pioche est vide. Choisissez-en un autre.");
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

    // Écran de transition entre deux joueurs
    effacerConsole();
    std::cout << "========================================\n";
    std::cout << "   C'est au tour de : " << joueurActuel.getNom() << "\n";
    std::cout << "========================================\n";
    attendreEntree("Appuyez sur Entrée quand vous êtes prêt...");

    bool cartePosee = false;
    while (!cartePosee) {
        effacerConsole();
        afficherMenuTour(joueurActuel);
        int choix = lireEntierBorne("Votre choix : ", 0, 5);

        effacerConsole();
        switch (choix) {
            case 1:
                afficherPlateau(joueurActuel);
                attendreEntree();
                break;
            case 2:
                afficherMain(joueurActuel);
                attendreEntree();
                break;
            case 3:
                afficherEtatGlobal();
                attendreEntree();
                break;
            case 4:
                actionConsulterPlateauAdverse();
                attendreEntree();
                break;
            case 5:
                cartePosee = demanderEtPoserCarte(indexJoueur);
                if (!cartePosee) {
                    attendreEntree();
                }
                break;
            case 0:
                if (lireConfirmation("Êtes-vous sûr de vouloir mettre la partie en pause et revenir à l'accueil ?")) {
                    return false;
                }
                break;
        }
    }

    // Une fois la carte posée, le joueur pioche si au moins une pioche n'est pas vide
    if (!jeu->aucuneCarteAPiocher()) {
        bool piocheReussie = false;
        while (!piocheReussie) {
            piocheReussie = demanderEtPiocher(indexJoueur);
        }
    }
    attendreEntree("\nFin de votre tour. Appuyez sur Entrée pour passer au joueur suivant...");
    return true;
}
void Controleur::detruirePartie() {
    delete tybor;
    tybor = nullptr;

    delete jeu;
    jeu = nullptr;

    libererVecteur(joueurs);
    libererVecteur(objectifs);
    libererVecteur(departs);
    libererVecteur(ressources);
    libererVecteur(dorures);

    objectifsCommuns[0] = nullptr;
    objectifsCommuns[1] = nullptr;
    modeSolo = false;
    partieEnCours = false;
}

void Controleur::creerNouvellePartie() {
    detruirePartie();

    // 1. Construction des 102 vraies cartes du jeu via CarteFactory
    objectifs  = CarteFactory::creerObjectifs();
    departs    = CarteFactory::creerDeparts();
    ressources = CarteFactory::creerRessources();
    dorures    = CarteFactory::creerDorures();

    // Mélange des objectifs et des cartes départ
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(objectifs.begin(), objectifs.end(), gen);
    std::shuffle(departs.begin(), departs.end(), gen);

    // 2. Configuration interactive des joueurs
    NiveauTybor niveau = NiveauTybor::Normal;
    joueurs = configurerJoueurs(modeSolo, niveau);
    const unsigned int nbJoueurs = static_cast<unsigned int>(joueurs.size());

    // 3. Tirage des 2 objectifs communs (les 2 premiers après mélange)
    objectifsCommuns[0] = objectifs[0];
    objectifsCommuns[1] = objectifs[1];

    // 4. Création de Jeu, de Tybor (si solo) et remplissage des 3 pioches
    jeu = new Jeu(joueurs.data(), nbJoueurs, 0, objectifsCommuns, 2);
    if (modeSolo) {
        tybor = new Tybor(niveau);
    }

    for (CarteRessource* c : ressources) {
        jeu->ajouterCarteRessource(c);
    }
    for (CarteDorure* c : dorures) {
        jeu->ajouterCarteDorure(c);
    }
    for (std::size_t i = 2; i < objectifs.size(); ++i) {
        jeu->ajouterCarteObjectif(objectifs[i]);
    }

    // 5. Distribution initiale, pose des cartes départ et choix des objectifs secrets
    initialiserPartie();
    partieEnCours = true;
}

int Controleur::afficherMenuAccueil() const {
    effacerConsole();
    std::cout << R"(
===============================================================

               ====   ===   ====   =====  =   =
              =      =   =  =   =  =       = = 
              =      =   =  =   =  ====     =  
              =      =   =  =   =  =       = = 
               ====   ===   ====   =====  =   =

=   =   ===   =====  =   =  ====    ===   =      =====   ====
==  =  =   =    =    =   =  =   =  =   =  =        =    =    
= = =  =====    =    =   =  ====   =====  =        =     === 
=  ==  =   =    =    =   =  =  =   =   =  =        =        =
=   =  =   =    =     ===   =   =  =   =  =====  =====  ==== 

===============================================================
)" << std::endl;

    if (partieEnCours) {
        std::cout << " 1. Reprendre la partie en cours\n"
                  << " 2. Démarrer une nouvelle partie\n"
                  << " 0. Quitter le programme\n\n";
        return lireEntierBorne("Votre choix : ", 0, 2);
    }

    std::cout << " 1. Nouvelle partie\n"
              << " 0. Quitter le programme\n\n";
    return lireEntierBorne("Votre choix : ", 0, 1);
}

void Controleur::lancerApplication() {
    while (true) {
        int choix = afficherMenuAccueil();

        if (partieEnCours && choix == 1) {
            // Reprendre la partie en cours sans rien réinitialiser
            bool terminee = lancerBoucleDeJeu();
            if (terminee) {
                detruirePartie();
            }
        }
        else if ((!partieEnCours && choix == 1) || (partieEnCours && choix == 2)) {
            if (partieEnCours) {
                if (!lireConfirmation("Une partie est déjà en cours. Voulez-vous vraiment l'abandonner pour en créer une nouvelle ?")) {
                    continue;
                }
            }
            creerNouvellePartie();
            bool terminee = lancerBoucleDeJeu();
            if (terminee) {
                detruirePartie();
            }
        }
        else if (choix == 0) {
            if (partieEnCours) {
                if (!lireConfirmation("Une partie est en cours. Voulez-vous vraiment quitter le programme ?")) {
                    continue;
                }
            }
            detruirePartie();
            std::cout << "\nMerci d'avoir joué à Codex Naturalis !\n";
            return;
        }
    }
}

bool Controleur::lancerBoucleDeJeu() {
    if (jeu == nullptr) return true;

    try {
        while (!jeu->estTerminee()) {
            bool continuer = jouerTour(jeu->getIndexJoueurCourant());
            if (!continuer) {
                return false; // Mise en pause : retour à l'accueil sans rien détruire
            }

            if (modeSolo && tybor != nullptr) {
                tybor->jouerTour(*jeu);
                attendreEntree("Fin du tour de Tybor. Appuyez sur Entrée pour continuer...");
            }

            if (!jeu->estTerminee()) {
                jeu->changerJoueurCourant();
            }
        }

        effacerConsole();
        std::cout << "\n========================================" << std::endl;
        std::cout << "FIN DE LA PARTIE ! CALCUL DES SCORES..." << std::endl;
        calculerScoresFinaux();
        afficherGagnant();
        attendreEntree("\nAppuyez sur Entrée pour revenir à l'accueil...");
        return true;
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

    if (modeSolo && tybor != nullptr) {
        std::cout << "Score final de Tybor Kwelein : "
                  << tybor->getScore() << " pts (aucun objectif final)" << std::endl;
    }
}

void Controleur::afficherGagnant() const {
    if (jeu->getNbJoueurs() == 0) return;

    if (modeSolo && tybor != nullptr) {
        Joueur& humain = jeu->getJoueur(0);
        int scoreHumain = humain.calculScoreFinal();
        int scoreTybor = static_cast<int>(tybor->getScore());

        std::cout << "=== RESULTAT DU MODE SOLO ===" << std::endl;
        if (scoreHumain > scoreTybor) {
            std::cout << "- " << humain.getNom() << " gagne contre Tybor avec "
                      << scoreHumain << " points contre " << scoreTybor << " !" << std::endl;
        } else if (scoreHumain < scoreTybor) {
            std::cout << "- Tybor Kwelein gagne avec " << scoreTybor
                      << " points contre " << scoreHumain << " !" << std::endl;
        } else {
            std::cout << "- Egalite : " << scoreHumain << " points partout !" << std::endl;
        }
        return;
    }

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

void Controleur::preparerPartieQt(
    bool solo,
    NiveauTybor niveau,
    const std::vector<std::pair<std::string, CouleurPion>>& specs) {
    if (solo && specs.size() != 1) {
        throw ExceptionRetry("Le mode solo nécessite exactement 1 joueur humain.");
    }
    if (!solo && (specs.size() < 2 || specs.size() > 4)) {
        throw ExceptionRetry("Le mode multijoueur nécessite entre 2 et 4 joueurs.");
    }

    std::unordered_set<CouleurPion> couleursUtilisees;
    for (const auto& [nom, couleur] : specs) {
        if (nom.empty()) {
            throw ExceptionRetry("Le nom d'un joueur ne peut pas être vide.");
        }
        if (!couleursUtilisees.insert(couleur).second) {
            throw ExceptionRetry("Chaque joueur doit avoir une couleur de pion unique.");
        }
    }

    detruirePartie();

    objectifs  = CarteFactory::creerObjectifs();
    departs    = CarteFactory::creerDeparts();
    ressources = CarteFactory::creerRessources();
    dorures    = CarteFactory::creerDorures();

    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(objectifs.begin(), objectifs.end(), gen);
    std::shuffle(departs.begin(), departs.end(), gen);

    modeSolo = solo;
    joueurs.clear();
    joueurs.reserve(specs.size());
    for (std::size_t i = 0; i < specs.size(); ++i) {
        joueurs.push_back(new Joueur(i + 1, specs[i].first, specs[i].second));
    }

    objectifsCommuns[0] = objectifs[0];
    objectifsCommuns[1] = objectifs[1];

    jeu = new Jeu(joueurs.data(),
                  static_cast<unsigned int>(joueurs.size()),
                  0,
                  objectifsCommuns,
                  2);

    if (modeSolo) {
        tybor = new Tybor(niveau);
    }

    for (CarteRessource* c : ressources) jeu->ajouterCarteRessource(c);
    for (CarteDorure* c : dorures)       jeu->ajouterCarteDorure(c);
    for (std::size_t i = 2; i < objectifs.size(); ++i) {
        jeu->ajouterCarteObjectif(objectifs[i]);
    }

    jeu->melangerPioches();
    jeu->initialiserCartesVisibles();

    if (modeSolo && tybor != nullptr) {
        tybor->initialiser(*jeu);
        jeu->getPisteScore().ajouterPion(&tybor->getPion());
    }

    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);
        if (!jeu->ressourcesVides()) j.getMain().ajouter_carte_main(jeu->piocherRessource());
        if (!jeu->ressourcesVides()) j.getMain().ajouter_carte_main(jeu->piocherRessource());
        if (!jeu->doruresVides())   j.getMain().ajouter_carte_main(jeu->piocherDorure());

        if (i < departs.size() && departs[i] != nullptr) {
            CarteDepart* dep = departs[i];
            if (!dep->getRecto()) dep->Retourner();
            j.getPlateau().poserCarte(dep, 0, 0);
        }

        if (!jeu->objectifsVides()) {
            CarteObjectif* secret = jeu->piocherObjectif();
            if (secret != nullptr) {
                j.getMain().ajouter_carte_objectif_secret(secret);
            }
        }

        for (unsigned int k = 0; k < jeu->getNbObjectifsCommuns() && k < 2; ++k) {
            CarteObjectif* objCommun = jeu->getObjectifCommun(k);
            if (objCommun != nullptr) {
                j.getMain().ajouter_carte_objectif_commun(objCommun);
            }
        }
    }

    partieEnCours = true;
}
    

