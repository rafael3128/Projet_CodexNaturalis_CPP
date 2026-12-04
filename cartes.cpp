#include"cartes.h"
#include<cstdlib> // pour la fin forcée

void ConstruireObjectif() {
    try {
    CarteObjectif carteo1(false, 1, 3, Condition::objet, {}, {Objet::plume, Objet::encre, Objet::parchemin}, CodeSchema());
    CarteObjectif carteo2(false, 2, 2, Condition::objet, {}, {Objet::parchemin, Objet::parchemin}, CodeSchema());
    CarteObjectif carteo3(false, 3, 2, Condition::objet, {}, {Objet::encre, Objet::encre}, CodeSchema());
    CarteObjectif carteo4(false, 4, 2, Condition::objet, {}, {Objet::plume, Objet::plume}, CodeSchema());
    CarteObjectif carteo5(false, 5, 2, Condition::schema, {}, {}, CodeSchema::diagonaleRouge);
    CarteObjectif carteo6(false, 6, 2, Condition::schema, {}, {}, CodeSchema::diagonaleVert);
    CarteObjectif carteo7(false, 7, 2, Condition::schema, {}, {}, CodeSchema::diagonaleBleu);
    CarteObjectif carteo8(false, 8, 2, Condition::schema, {}, {}, CodeSchema::diagonaleViolet);
    CarteObjectif carteo9(false, 9, 3, Condition::schema, {}, {}, CodeSchema::LRougeVert);
    CarteObjectif carteo10(false, 10, 3, Condition::schema, {}, {}, CodeSchema::JVertViolet);
    CarteObjectif carteo11(false, 11, 3, Condition::schema, {}, {}, CodeSchema::LInvBleuRouge);
    CarteObjectif carteo12(false, 12, 3, Condition::schema, {}, {}, CodeSchema::JInvVioletBleu);
    CarteObjectif carteo13(false, 13, 2, Condition::ressource, {Ressource::champignon, Ressource::champignon, Ressource::champignon}, {}, CodeSchema()); 
    CarteObjectif carteo14(false, 14, 2, Condition::ressource, {Ressource::plante, Ressource::plante, Ressource::plante}, {}, CodeSchema());
    CarteObjectif carteo15(false, 15, 2, Condition::ressource, {Ressource::insecte, Ressource::insecte, Ressource::insecte}, {}, CodeSchema());
    CarteObjectif carteo16(false, 16, 2, Condition::ressource, {Ressource::animal, Ressource::animal, Ressource::animal}, {}, CodeSchema());
} catch (const ExceptionGrave& e) {
    std::cerr << "Erreur lors de la construction des cartes objectif: " << e.getMessage() << std::endl;
    std::exit(EXIT_FAILURE); 
    };

};

void ConstruireDepart() {
    try {
    CarteDepart carte17(17, {Coin(1,Etat::visible, Symbole::champignon), Coin(2,Etat::visible, Symbole::plante), Coin(3,Etat::visible, Symbole::insecte), Coin(4,Etat::visible, Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::plante), Coin(3,Etat::visible, Symbole::insecte), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::plante,Symbole::vide,Symbole::vide}, true, TypeCarte::depart, Couleur::gris);
    CarteDepart carte18(18, {Coin(1,Etat::visible, Symbole::plante), Coin(2,Etat::visible, Symbole::animal), Coin(3,Etat::visible, Symbole::champignon), Coin(4,Etat::visible, Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::animal), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::champignon)}, {Symbole::champignon,Symbole::vide,Symbole::vide}, true, TypeCarte::depart, Couleur::gris);
    CarteDepart carte19(19, {Coin(1,Etat::visible, Symbole::insecte), Coin(2,Etat::visible, Symbole::animal), Coin(3,Etat::visible, Symbole::champignon), Coin(4,Etat::visible, Symbole::plante)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::plante,Symbole::champignon, Symbole::vide}, true, TypeCarte::depart, Couleur::gris);
    CarteDepart carte20(20, {Coin(1,Etat::visible, Symbole::plante), Coin(2,Etat::visible, Symbole::insecte), Coin(3,Etat::visible, Symbole::animal), Coin(4,Etat::visible, Symbole::champignon)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::animal,Symbole::insecte, Symbole::vide}, true, TypeCarte::depart, Couleur::gris);
    CarteDepart carte21(21, {Coin(1,Etat::visible, Symbole::insecte), Coin(2,Etat::visible, Symbole::champignon), Coin(3,Etat::visible, Symbole::plante), Coin(4,Etat::visible, Symbole::animal)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::visible, Symbole::vide), Coin(4,Etat::visible, Symbole::vide)}, {Symbole::animal,Symbole::insecte, Symbole::plante}, true, TypeCarte::depart, Couleur::gris);
    CarteDepart carte22(22, {Coin(1,Etat::visible, Symbole::champignon), Coin(2,Etat::visible, Symbole::animal), Coin(3,Etat::visible, Symbole::plante), Coin(4,Etat::visible, Symbole::insecte)}, {Coin(1,Etat::visible,Symbole::vide), Coin(2,Etat::visible, Symbole::vide), Coin(3,Etat::cache, Symbole::vide), Coin(4,Etat::cache, Symbole::vide)}, {Symbole::plante, Symbole::animal,Symbole::champignon}, true, TypeCarte::depart, Couleur::gris);
} catch (const ExceptionGrave& e) {
    std::cout << "Erreur lors de la construction des cartes départ: " << e.getMessage();
    std::exit(EXIT_FAILURE);
}
};