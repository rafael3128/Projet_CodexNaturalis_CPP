
#include <array>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Controleur.h"
#include "Jeu.h"
#include "Pioche.h"
#include "cartes.h"
#include "joueur.h"
#include "pion.h"

namespace {
    std::array<Coin, 4> creerCoins(Etat etat, Symbole s1, Symbole s2, Symbole s3, Symbole s4) {
        return { Coin(1, etat, s1), Coin(2, etat, s2), Coin(3, etat, s3), Coin(4, etat, s4) };
    }
}

int main() {
    bool erreur = true;
    while (erreur !=false) {
    try {
    std::vector<Carte*> cartesAllouees;

    // 1. Cartes ressource de test
    for (unsigned int i = 1; i <= 8; ++i) {
        auto recto = creerCoins(Etat::visible, Symbole::plante, Symbole::vide, Symbole::vide, Symbole::champignon);
        auto verso = creerCoins(Etat::cache, Symbole::vide, Symbole::vide, Symbole::vide, Symbole::vide);
        unsigned int pts = (i % 3 == 0) ? 1 : 0;

        cartesAllouees.push_back(new CarteRessource(i, recto, verso, Couleur::vert, pts));
    }

    // 2. Cartes dorure de test
    for (unsigned int i = 101; i <= 104; ++i) {
        auto recto = creerCoins(Etat::visible, Symbole::plume, Symbole::vide, Symbole::vide, Symbole::vide);
        auto verso = creerCoins(Etat::cache, Symbole::vide, Symbole::vide, Symbole::vide, Symbole::vide);
        std::unordered_map<Ressource, int> condPlacement;

        cartesAllouees.push_back(new CarteDorure(i, recto, verso, Couleur::bleu, 2, condPlacement, ConditionScore::rien));
    }

    // 3. Joueurs et objectifs de test
   std::vector<Joueur*> joueurs = Controleur::configurerJoueurs();
    const unsigned int nbJoueurs = static_cast<unsigned int>(joueurs.size());

    CarteObjectif* objectifs[2] = { nullptr, nullptr };

    // 4. Création de Jeu et remplissage des pioches
    Jeu jeu(joueurs.data(), nbJoueurs, 0, objectifs, 0);

    for (Carte* c : cartesAllouees) {
        if (dynamic_cast<CarteDorure*>(c) != nullptr) {
            jeu.ajouterCarteDorure(c);
        } else {
            jeu.ajouterCarteRessource(c);
        }
    }

    // 5. Lancement de la partie en console
    Controleur controleur(&jeu);
    controleur.lancerBoucleDeJeu();

    // 6. Nettoyage mémoire propre
    for (Carte* c : cartesAllouees) {
        delete c;
    }
    cartesAllouees.clear();

    for (unsigned int i = 0; i < nbJoueurs; ++i) {
        delete joueurs[i];
        joueurs[i] = nullptr;
    }

    return 0;
}
    catch (const ExceptionGrave& e) {
        std::cerr << "Erreur critique : " << e.getMessage() << std::endl;
        return EXIT_FAILURE;
    }

    catch (const std::exception& e) {// a remplacer par ExceptionRetry ou ExceptionGrave selon le contexte
        std::cerr << "Erreur : " << e.what() << std::endl;
        erreur = true;
    }
}
};
