#include"joueur.h"
// --------- code source de joueur et main --------------

// MÉTHODES POUR JOUEUR

void Joueur::majScore(){

}


int Joueur::calculScoreFinal(){


    
}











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