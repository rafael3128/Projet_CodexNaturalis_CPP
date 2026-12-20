#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <unordered_map>
#include "cartes.h"
#include "pion.h"

class Jeu;
class Tybor;

enum class NiveauTybor {
    Facile,
    Normal,
    Difficile
};

// Design Pattern Strategy : interface abstraite définissant le comportement de l'IA Tybor
class StrategieTybor {
public:
    virtual ~StrategieTybor() = default;

    virtual unsigned int getNbCartesDepart() const = 0;
    virtual unsigned int getScoreInitial() const = 0;
    virtual std::string getNom() const = 0;
    virtual void executerTour(Tybor& tybor, Jeu& jeu) const = 0;
};

// Stratégie Facile : 2 ressources de départ, 0 pt d'avance, ne bloque pas les objectifs communs
class StrategieTyborFacile : public StrategieTybor {
public:
    unsigned int getNbCartesDepart() const override { return 2u; }
    unsigned int getScoreInitial() const override { return 0u; }
    std::string getNom() const override { return "Facile"; }
    void executerTour(Tybor& tybor, Jeu& jeu) const override;
};

// Stratégie Normal : 4 ressources de départ, 0 pt d'avance, bloque les dorures 5 pts et objectifs communs
class StrategieTyborNormal : public StrategieTybor {
public:
    unsigned int getNbCartesDepart() const override { return 4u; }
    unsigned int getScoreInitial() const override { return 0u; }
    std::string getNom() const override { return "Normal"; }
    void executerTour(Tybor& tybor, Jeu& jeu) const override;
};

// Stratégie Difficile : 4 ressources de départ, 4 pts d'avance, priorise la colonne la plus rentable
class StrategieTyborDifficile : public StrategieTybor {
public:
    unsigned int getNbCartesDepart() const override { return 4u; }
    unsigned int getScoreInitial() const override { return 4u; }
    std::string getNom() const override { return "Difficile"; }
    void executerTour(Tybor& tybor, Jeu& jeu) const override;
};

// Contexte du pattern Strategy : gère l'état de Tybor et délègue ses décisions à sa stratégie
class Tybor {
private:
    Pion pion;
    std::unordered_map<Ressource, unsigned int> ressources;
    unsigned int score = 0;
    std::unique_ptr<StrategieTybor> strategie;

    static std::unique_ptr<StrategieTybor> creerStrategie(NiveauTybor niveau);

    bool correspondObjet(const CarteObjectif& objectif,
                         const CarteDorure& dorure) const;
    bool correspondRessource(const CarteObjectif& objectif,
                             const CarteDorure& dorure) const;
    bool correspondSchema(const CarteObjectif& objectif,
                          const CarteDorure& dorure) const;

public:
    explicit Tybor(NiveauTybor niveau);
    explicit Tybor(std::unique_ptr<StrategieTybor> strat);
    ~Tybor() = default;

    Tybor(const Tybor&) = delete;
    Tybor& operator=(const Tybor&) = delete;

    // Changement dynamique de stratégie (cœur du pattern Strategy)
    void setStrategie(std::unique_ptr<StrategieTybor> nouvelleStrategie);
    const StrategieTybor& getStrategie() const { return *strategie; }

    // Opérations de jeu déléguées à la stratégie
    void initialiser(Jeu& jeu);
    void jouerTour(Jeu& jeu);

    // Primitives métier utilisées par les stratégies concrètes
    static Ressource ressourceDeCouleur(Couleur couleur);
    bool possedeLesRessources(
        const std::unordered_map<Ressource, int>& exigences
    ) const;
    bool correspondAUnObjectifCommun(
        const Jeu& jeu,
        const CarteDorure& dorure
    ) const;
    void ajouterRessource(Ressource ressource);
    void ajouterPoints(Jeu& jeu, unsigned int points);

    unsigned int getScore() const { return score; }
    unsigned int getNombreRessource(Ressource ressource) const {
        const auto it = ressources.find(ressource);
        return (it == ressources.end()) ? 0u : it->second;
    }
    Pion& getPion() { return pion; }
    const Pion& getPion() const { return pion; }

    void afficherRessources(std::ostream& sortie) const;
};
