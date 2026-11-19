#include"joueur.h"
// --------- code source de joueur et main --------------

// MÉTHODES POUR JOUEUR

void Joueur::majScore(int point){
    if (point > 0) {
        score += point;
    }
}


int Joueur::calculScoreFinal() {
    int scoreBonus = 0;

    // on récupère les objectifs 
    const CarteObjectif* objSecret = main->getCarteObjectifSecret();
    const CarteObjectif* objCommun = main->getCarteObjectifCommun();

    // on utilise les évaluations du plateau
    if (objSecret != nullptr) {
        scoreBonus += plateau->evaluerObjectif(objSecret);
    }
    if (objCommun != nullptr) {
        scoreBonus += plateau->evaluerObjectif(objCommun);
    }

    return score + scoreBonus;
}

// fonction évaluerobjectif encore a définir dans la classe plateau ? 








// MÉTHODES POUR MAIN

void Main::ajouter_carte_main(Carte *c ){
    if (c == nullptr){
        throw std::invalid_argument("Aucune carte à piocher");
    }
    if (nbCarte == maxCarte){
        throw std::out_of_range("La main est pleine, impossible de piocher");
    } else {
        carteMain[nbCarte++] = c;
    }
}

void Main::main_depart(Pioche& pioche) {
    while (nbCarte < maxCarte) {
        Carte* nouvelleCarte = pioche.piocher();
        ajouter_carte_main(nouvelleCarte);
    }
}

const Carte* Main::retirer_carte_main(int indice){
    if (indice < 0 || indice >= nbCarte)
        return nullptr;
    else {
        auto retour = carteMain[indice];
        for (int i = indice; i<nbCarte-1;i++){
            carteMain[i] = carteMain[i+1];
        }
        nbCarte--;
        carteMain[nbCarte] = nullptr;

        
        return retour; 
    }
}

void Main::ajouter_carte_objectif_commun(CarteObjectif *c) {
    if (c == nullptr) {
        throw std::invalid_argument("Impossible d'ajouter une carte objectif commun vide.");
    }
    carteObjectifCommun = c;
}

void Main::ajouter_carte_objectif_secret(CarteObjectif *c) {
    if (c == nullptr) {
        throw std::invalid_argument("Impossible d'ajouter une carte objectif secret vide.");
    }
    carteObjectifSecret = c;
}