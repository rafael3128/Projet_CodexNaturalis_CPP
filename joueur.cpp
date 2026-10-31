#include"joueur.h"

void ajouter_carte_main(Carte *c ){
    if (c == nullptr){
        throw std::invalid_argument("Aucune carte à piocher");
    }
    if (nbCarte == maxCarte){
        throw std::out_of_range("La main est pleine, impossible de piocher");
    } else {
        carteMain[nbCarte++] = c;
    }
}

void main_depart(Pioche& pioche) {
    while (nbCarte < maxCarte) {
        Carte* nouvelleCarte = pioche.piocher();
        ajouter_carte_main(nouvelleCarte);
    }
}