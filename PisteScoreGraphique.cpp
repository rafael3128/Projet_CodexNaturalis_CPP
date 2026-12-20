#include "PisteScoreGraphique.h"

#include "Jeu.h"
#include "PisteScore.h"
#include "Tybor.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayoutItem>
#include <QString>
#include <QVBoxLayout>

#include <stdexcept>

PisteScoreGraphique::PisteScoreGraphique(QWidget* parent)
    : QWidget(parent) {
    auto* layoutPrincipal = new QVBoxLayout(this);
    auto* grille = new QGridLayout();
    grille->setContentsMargins(4, 4, 4, 4);
    grille->setSpacing(4);

    for (int position = 0; position < nombreCases; ++position) {
        auto* cellule = new QFrame(this);
        cellule->setFrameShape(QFrame::StyledPanel);
        cellule->setMinimumSize(56, 44);
        if (position == 20) {
            cellule->setStyleSheet("QFrame { background-color: #f0c040; border: 2px solid #b8860b; }");
        } else {
            cellule->setStyleSheet("QFrame { background-color: #f4f1e8; }");
        }

        auto* contenu = new QVBoxLayout(cellule);
        contenu->setContentsMargins(3, 2, 3, 2);
        contenu->setSpacing(2);

        auto* etiquette = new QLabel(QString::number(position), cellule);
        etiquette->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        contenu->addWidget(etiquette);

        auto* lignePions = new QHBoxLayout();
        lignePions->setSpacing(2);
        lignePions->addStretch();
        contenu->addLayout(lignePions);
        layoutsPions[static_cast<std::size_t>(position)] = lignePions;

        grille->addWidget(cellule, position / 10, position % 10);
    }

    layoutPrincipal->addLayout(grille);
    layoutLegende = new QHBoxLayout();
    layoutLegende->setSpacing(12);
    layoutPrincipal->addLayout(layoutLegende);
}

void PisteScoreGraphique::rafraichir(
    const PisteScore& pisteScore,
    const Jeu& jeu,
    const Tybor* tybor
) {
    for (QHBoxLayout* layout : layoutsPions) {
        while (QLayoutItem* item = layout->takeAt(0)) {
            delete item->widget();
            delete item;
        }
    }
    while (QLayoutItem* item = layoutLegende->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    layoutLegende->addWidget(new QLabel("Joueurs :", this));

    constexpr std::array<CouleurPion, 4> couleurs = {
        CouleurPion::Rouge,
        CouleurPion::Bleu,
        CouleurPion::Vert,
        CouleurPion::Violet
    };

    const auto couleurCss = [](CouleurPion couleur) {
        switch (couleur) {
        case CouleurPion::Rouge:  return QString("#e53935");
        case CouleurPion::Bleu:   return QString("#1e88e5");
        case CouleurPion::Vert:   return QString("#43a047");
        case CouleurPion::Violet: return QString("#8e24aa");
        }
        return QString("#333333");
    };

    const auto ajouterLegende = [&](const QString& nom, CouleurPion couleur, int score) {
        auto* widgetEntree = new QWidget(this);
        auto* entree = new QHBoxLayout(widgetEntree);
        entree->setContentsMargins(0, 0, 0, 0);
        auto* marqueur = new QLabel(widgetEntree);
        marqueur->setFixedSize(14, 14);
        marqueur->setStyleSheet(
            QString("background-color: %1; border: 1px solid #333; border-radius: 7px;")
                .arg(couleurCss(couleur))
        );
        entree->addWidget(marqueur);
        auto* etiquette = new QLabel(QString("%1 (%2 pts)").arg(nom).arg(score), widgetEntree);
        etiquette->setTextFormat(Qt::PlainText);
        entree->addWidget(etiquette);
        layoutLegende->addWidget(widgetEntree);
    };

    for (unsigned int i = 0; i < jeu.getNbJoueurs(); ++i) {
        const Joueur& joueur = jeu.getJoueur(i);
        ajouterLegende(
            QString::fromStdString(joueur.getNom()),
            joueur.getPion().getCouleur(),
            joueur.getScore()
        );
    }

    if (tybor != nullptr) {
        ajouterLegende(
            "Tybor Kwelein",
            tybor->getPion().getCouleur(),
            static_cast<int>(tybor->getScore())
        );
    }
    layoutLegende->addStretch();

    for (CouleurPion couleur : couleurs) {
        const Pion* pion = pisteScore.retrouverPion(couleur);
        if (pion == nullptr) {
            continue;
        }

        const int position = pion->getPosition();
        if (position < 0 || position >= nombreCases) {
            throw std::out_of_range("Position de pion hors de la piste de score");
        }

        QString nomPion = QString::fromStdString(pion->getCouleurString());
        for (unsigned int i = 0; i < jeu.getNbJoueurs(); ++i) {
            const Joueur& joueur = jeu.getJoueur(i);
            if (joueur.getPion().getCouleur() == couleur) {
                nomPion = QString::fromStdString(joueur.getNom());
                break;
            }
        }
        if (tybor != nullptr && tybor->getPion().getCouleur() == couleur) {
            nomPion = "Tybor Kwelein";
        }

        auto* marqueur = new QLabel();
        marqueur->setFixedSize(14, 14);
        marqueur->setToolTip(QString("%1 — %2 pts").arg(nomPion).arg(position));
        marqueur->setStyleSheet(
            QString("background-color: %1; border: 1px solid #333; border-radius: 7px;")
                .arg(couleurCss(couleur))
        );
        layoutsPions[static_cast<std::size_t>(position)]->insertWidget(0, marqueur);
    }

    for (QHBoxLayout* layout : layoutsPions) {
        layout->addStretch();
    }
}
