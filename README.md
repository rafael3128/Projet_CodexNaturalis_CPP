# Codex Naturalis

Projet étudiant réalisé en C++ dans le cadre de l'UV LO21 à l'UTC. Il propose une adaptation du jeu de société *Codex Naturalis*, avec une version jouable dans le terminal et une interface graphique Qt.

## Fonctionnalités

- Parties multijoueurs locales de 2 à 4 joueurs.
- Mode solo contre Tybor Kwelein, avec trois niveaux de difficulté.
- Pose de cartes, gestion des ressources, objectifs et calcul des scores.
- Interface graphique Qt avec glisser-déposer, ainsi qu'une version console.

## Prérequis

- Un compilateur C++ compatible avec C++17.
- CMake 3.16 ou plus récent.
- Qt 6 avec le module Widgets pour compiler l'interface graphique.

## Compilation

Depuis la racine du dépôt :

```sh
cmake -S . -B build
cmake --build build
```

Si CMake ne trouve pas Qt 6, indiquez son emplacement avec `CMAKE_PREFIX_PATH` ou `Qt6_DIR`.

## Lancement

L'interface graphique :

```sh
./build/LO21-CodexNaturalis-Qt
```

La version console :

```sh
./build/LO21-CodexNaturalis
```

## Organisation du projet

- Le modèle du jeu et ses règles sont répartis dans les fichiers `Jeu`, `joueur`, `cartes`, `Plateau`, `Tybor` et `Controleur`.
- L'interface Qt se trouve principalement dans `FenetrePrincipale` et les widgets associés.
- Les illustrations des cartes et les ressources Qt sont dans `cartes/`.

## Crédits et droits

Projet pédagogique non officiel, réalisé autour du jeu *Codex Naturalis*. Les noms, règles, illustrations et autres éléments du jeu peuvent appartenir à leurs ayants droit. Avant toute redistribution publique, vérifiez que vous êtes autorisés à publier les ressources graphiques incluses.
