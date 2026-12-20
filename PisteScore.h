#ifndef PISTESCORE_H
#define PISTESCORE_H

#include <vector>
#include <array>
#include <iostream>
#include <algorithm>
#include "pion.h"
#include "exception.h"

class PisteScore {
private:
    std::vector<Pion*> pions; // Ensemble de pions (vecteur de pointeurs)

public:
    PisteScore() = default;

    // Ajouter un pion
    void ajouterPion(Pion* pion) {
        if (pion == nullptr) {
            throw ExceptionGrave("Impossible d'ajouter un pion nul sur la piste de score.");
        }
        pions.push_back(pion);
    }

    // Ajouter des points à un pion
    void ajouterPoints(Pion* pion, int points) {
        if (pion == nullptr) {
            throw ExceptionGrave("Impossible d'ajouter des points à un pion nul.");
        }
        pion->avancer(points);
    }

    // Retrouver un pion (ou son nombre de points) selon sa couleur
    Pion* retrouverPion(CouleurPion couleur) {
        for (auto* pion : pions) {
            if (pion != nullptr && pion->getCouleur() == couleur) {
                return pion;
            }
        }
        return nullptr; // Retourne nullptr si le pion n'est pas trouvé
    }

    const Pion* retrouverPion(CouleurPion couleur) const {
        for (const Pion* pion : pions) {
            if (pion != nullptr && pion->getCouleur() == couleur) {
                return pion;
            }
        }
        return nullptr;
    }

    // Vérifier si la fin de partie est déclenchée (>= 20 points)
    bool estFinDePartie() const {
        for (const auto* pion : pions) {
            if (pion != nullptr && pion->getPosition() >= 20) {
                return true;
            }
        }
        return false;
    }

    void afficher(std::ostream& sortie = std::cout) const {
        if (!sortie) {
            throw ExceptionGrave("Le flux de sortie de la piste de score est invalide");
        }

        constexpr int nombreCases = 30;
        constexpr int casesParRangee = 10;
        constexpr std::size_t largeurCase = 5;
        std::array<std::vector<const Pion*>, nombreCases> pionsParCase;

        const auto codeCouleur = [](CouleurPion couleur) {
            switch (couleur) {
                case CouleurPion::Rouge: return 'R';
                case CouleurPion::Bleu: return 'B';
                case CouleurPion::Vert: return 'G';
                case CouleurPion::Violet: return 'V';
            }
            return '?';
        };
        const auto couleurTerminal = [](CouleurPion couleur) {
            switch (couleur) {
                case CouleurPion::Rouge: return "\033[31m";
                case CouleurPion::Bleu: return "\033[34m";
                case CouleurPion::Vert: return "\033[32m";
                case CouleurPion::Violet: return "\033[35m";
            }
            return "\033[0m";
        };

        for (const Pion* pion : pions) {
            if (pion == nullptr) continue;
            const int position = pion->getPosition();
            if (position >= 0 && position < nombreCases) {
                pionsParCase[static_cast<std::size_t>(position)].push_back(pion);
            }
        }

        sortie << "Piste de score\n";
        for (int debut = 0; debut < nombreCases; debut += casesParRangee) {
            for (int colonne = 0; colonne < casesParRangee; ++colonne) {
                sortie << "+-----";
            }
            sortie << "+\n";

            for (int colonne = 0; colonne < casesParRangee; ++colonne) {
                const int position = debut + colonne;
                std::string etiquette = std::to_string(position);
                if (etiquette.size() < 2) etiquette = "0" + etiquette;
                etiquette += std::string(largeurCase - etiquette.size(), ' ');
                sortie << '|' << etiquette;
            }
            sortie << "|\n";

            for (int colonne = 0; colonne < casesParRangee; ++colonne) {
                const int position = debut + colonne;
                const auto& pionsCase = pionsParCase[static_cast<std::size_t>(position)];
                const std::size_t nombrePions = std::min(pionsCase.size(), largeurCase);
                const std::size_t espacesGauche = (largeurCase - nombrePions) / 2;
                sortie << '|' << std::string(espacesGauche, ' ');
                for (std::size_t index = 0; index < nombrePions; ++index) {
                    const Pion* pion = pionsCase[index];
                    sortie << couleurTerminal(pion->getCouleur())
                           << codeCouleur(pion->getCouleur()) << "\033[0m";
                }
                sortie << std::string(largeurCase - espacesGauche - nombrePions, ' ');
            }
            sortie << "|\n";
        }

        for (int colonne = 0; colonne < casesParRangee; ++colonne) {
            sortie << "+-----";
        }
        sortie << "+\nR = rouge, B = bleu, G = vert, V = violet\n";
    }
};


#endif