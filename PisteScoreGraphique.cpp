#include "PisteScoreGraphique.h"

#include "PisteScore.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayoutItem>
#include <QVBoxLayout>

#include <stdexcept>

PisteScoreGraphique::PisteScoreGraphique(QWidget* parent)
    : QWidget(parent) {
    auto* grille = new QGridLayout(this);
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
}

void PisteScoreGraphique::rafraichir(const PisteScore& pisteScore) {
    for (QHBoxLayout* layout : layoutsPions) {
        while (QLayoutItem* item = layout->takeAt(0)) {
            delete item->widget();
            delete item;
        }
    }

    constexpr std::array<CouleurPion, 4> couleurs = {
        CouleurPion::Rouge,
        CouleurPion::Bleu,
        CouleurPion::Vert,
        CouleurPion::Violet
    };

    for (CouleurPion couleur : couleurs) {
        const Pion* pion = pisteScore.retrouverPion(couleur);
        if (pion == nullptr) {
            continue;
        }

        const int position = pion->getPosition();
        if (position < 0 || position >= nombreCases) {
            throw std::out_of_range("Position de pion hors de la piste de score");
        }

        QString couleurCss;
        switch (couleur) {
        case CouleurPion::Rouge:  couleurCss = "#e53935"; break;
        case CouleurPion::Bleu:   couleurCss = "#1e88e5"; break;
        case CouleurPion::Vert:   couleurCss = "#43a047"; break;
        case CouleurPion::Violet: couleurCss = "#8e24aa"; break;
        }

        auto* marqueur = new QLabel();
        marqueur->setFixedSize(14, 14);
        marqueur->setToolTip(QString::fromStdString(pion->getCouleurString()));
        marqueur->setStyleSheet(
            QString("background-color: %1; border: 1px solid #333; border-radius: 7px;")
                .arg(couleurCss)
        );
        layoutsPions[static_cast<std::size_t>(position)]->insertWidget(0, marqueur);
    }

    for (QHBoxLayout* layout : layoutsPions) {
        layout->addStretch();
    }
}
