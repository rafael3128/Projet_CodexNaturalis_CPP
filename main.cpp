#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

#include "Controleur.h"
#include "Jeu.h"
#include "cartes.h"
#include "joueur.h"
#include "pion.h"

int main() {
    try {
    // 1. Construction des 102 vraies cartes du jeu
    std::vector<CarteObjectif*> objectifs = ConstruireObjectif();
    std::vector<CarteDepart*> departs = ConstruireDepart();
    std::vector<CarteRessource*> ressources = ConstruireRessource();
    std::vector<CarteDorure*> dorures = ConstruireDorure();

    // Mélange des objectifs et des cartes départ
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(objectifs.begin(), objectifs.end(), gen);
    std::shuffle(departs.begin(), departs.end(), gen);

    // 2. Configuration interactive des joueurs
    bool modeSolo = false;
    NiveauTybor niveau = NiveauTybor::Normal;
    std::vector<Joueur*> joueurs = Controleur::configurerJoueurs(modeSolo, niveau);
    const unsigned int nbJoueurs = static_cast<unsigned int>(joueurs.size());

    // 3. Tirage des 2 objectifs communs (les 2 premiers après mélange)
    CarteObjectif* objectifsCommuns[2] = { objectifs[0], objectifs[1] };

    // 4. Création de Jeu et remplissage des 3 pioches
    Jeu jeu(joueurs.data(), nbJoueurs, 0, objectifsCommuns, 2);

    for (CarteRessource* c : ressources) {
        jeu.ajouterCarteRessource(c);
    }
    for (CarteDorure* c : dorures) {
        jeu.ajouterCarteDorure(c);
    }
    // Les 14 objectifs restants vont dans la pioche des objectifs secrets
    for (std::size_t i = 2; i < objectifs.size(); ++i) {
        jeu.ajouterCarteObjectif(objectifs[i]);
    }

    // 5. Pose d'une carte départ en (0, 0) sur le plateau de chaque joueur
    for (unsigned int i = 0; i < nbJoueurs; ++i) {
        joueurs[i]->getPlateau().poserCarte(departs[i], 0, 0);
    }

    // 6. Lancement de la partie en console
    Controleur controleur(&jeu, modeSolo, niveau);
    controleur.lancerBoucleDeJeu();

    // 7. Nettoyage mémoire propre
    for (CarteObjectif* c : objectifs) delete c;
    for (CarteDepart* c : departs) delete c;
    for (CarteRessource* c : ressources) delete c;
    for (CarteDorure* c : dorures) delete c;
    for (Joueur* j : joueurs) delete j;

    return 0;

 } catch (const ExceptionGrave& e) {
        std::cerr << "Erreur critique : " << e.getMessage() << std::endl;
        return EXIT_FAILURE;
    }

    catch (const std::exception& e) {// a remplacer par ExceptionRetry ou ExceptionGrave selon le contexte
        std::cerr << "Erreur : " << e.what() << std::endl;
    }
}

