#pragma once
#include "cartes.h"
#include <random>
#include <algorithm>


enum class TypePioche {
	RESSOURCES, DORURE
};

class Pioche {

	Carte** cartes;
	unsigned int nbCartes;
	TypePioche type;

public:
	Pioche(unsigned int taille, TypePioche t):type(t), nbCartes(taille){
		cartes = new Carte * [taille];

		for (unsigned int i = 0; i < taille; i++)
			cartes[i] = nullptr;
	};

	~Pioche() {
		delete[] cartes;
	}

	Carte* piocher() {
		if (estVide()) {
			return nullptr;
		}

		return cartes[--nbCartes];

	}

	bool estVide() const {
		return nbCartes == 0;
	}

	void melanger() {
		std::random_device rd;
		std::mt19937 gen(rd());

		std::shuffle(cartes, cartes + nbCartes, gen);

	}

	TypePioche getType() const{
		return type;
	}

	Pioche(const Pioche&) = delete;
	Pioche& operator=(const Pioche&) = delete;

};


