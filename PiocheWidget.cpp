
#include "PiocheWidget.h"
#include "Jeu.h"
#include "cartes.h"
#include "cartesgraphiques.h"

#include <QDebug>
#include <QGridLayout>
#include <QVBoxLayout>

namespace {
    constexpr int largeurBoutonCartePioche = 144;
    constexpr int hauteurBoutonCartePioche = 98;
    constexpr int largeurImageCartePioche = 134;
    constexpr int hauteurImageCartePioche = 90;

    void majBoutonCarte(QPushButton* btn, const CarteCoins* c, bool recto, bool actif, const QString& libelle) {
        if (c != nullptr) {
            const QPixmap pix = pixmapCarteCoins(
                c,
                recto,
                QSize(largeurImageCartePioche, hauteurImageCartePioche)
            );
            if (pix.isNull()) {
                btn->setIcon(QIcon());
                btn->setText(QString("%1 #%2").arg(libelle).arg(c->getId()));
            } else {
                btn->setText("");
                btn->setIcon(QIcon(pix));
                btn->setIconSize(pix.size());
            }
        } else {
            btn->setIcon(QIcon());
            btn->setText("Vide");
        }
        btn->setEnabled(actif && c != nullptr);
    }
}

PiocheWidget::PiocheWidget(QWidget* parent)
    : QWidget(parent) {
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 0, 4, 0);
    mainLayout->setSpacing(8);

    lblEtat = new QLabel("Pioches", this);
    lblEtat->setStyleSheet("font-size: 15px; font-weight: bold;");
    lblEtat->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(lblEtat);

    auto* grid = new QGridLayout();
    grid->setSpacing(8);

    auto* lblRessources = new QLabel("Ressources", this);
    lblRessources->setStyleSheet("font-weight: bold;");
    lblRessources->setAlignment(Qt::AlignCenter);
    grid->addWidget(lblRessources, 0, 0);

    auto* lblDorures = new QLabel("Dorures", this);
    lblDorures->setStyleSheet("font-weight: bold;");
    lblDorures->setAlignment(Qt::AlignCenter);
    grid->addWidget(lblDorures, 0, 1);

    for (int i = 0; i < 2; ++i) {
        btnsRessourceVisible[i] = new QPushButton(this);
        btnsRessourceVisible[i]->setFixedSize(largeurBoutonCartePioche, hauteurBoutonCartePioche);
        grid->addWidget(btnsRessourceVisible[i], i + 1, 0);

        btnsDorureVisible[i] = new QPushButton(this);
        btnsDorureVisible[i]->setFixedSize(largeurBoutonCartePioche, hauteurBoutonCartePioche);
        grid->addWidget(btnsDorureVisible[i], i + 1, 1);
    }

    btnPiocheRessource = new QPushButton(this);
    btnPiocheRessource->setFixedSize(largeurBoutonCartePioche, hauteurBoutonCartePioche);
    grid->addWidget(btnPiocheRessource, 3, 0);

    btnPiocheDorure = new QPushButton(this);
    btnPiocheDorure->setFixedSize(largeurBoutonCartePioche, hauteurBoutonCartePioche);
    grid->addWidget(btnPiocheDorure, 3, 1);

    lblNbPiocheRessource = new QLabel(this);
    lblNbPiocheRessource->setAlignment(Qt::AlignCenter);
    grid->addWidget(lblNbPiocheRessource, 4, 0);

    lblNbPiocheDorure = new QLabel(this);
    lblNbPiocheDorure->setAlignment(Qt::AlignCenter);
    grid->addWidget(lblNbPiocheDorure, 4, 1);

    mainLayout->addLayout(grid);
    mainLayout->addStretch();

    connect(btnsRessourceVisible[0], &QPushButton::clicked, this, [this]() { emit cartePiochee(1); });
    connect(btnsRessourceVisible[1], &QPushButton::clicked, this, [this]() { emit cartePiochee(2); });
    connect(btnPiocheRessource, &QPushButton::clicked, this, [this]() { emit cartePiochee(3); });
    connect(btnsDorureVisible[0], &QPushButton::clicked, this, [this]() { emit cartePiochee(4); });
    connect(btnsDorureVisible[1], &QPushButton::clicked, this, [this]() { emit cartePiochee(5); });
    connect(btnPiocheDorure, &QPushButton::clicked, this, [this]() { emit cartePiochee(6); });
}

void PiocheWidget::rafraichir(const Jeu* jeu, bool actif) {
    if (jeu == nullptr) {
        setEnabled(false);
        return;
    }

    for (unsigned int i = 0; i < 2; ++i) {
        majBoutonCarte(btnsRessourceVisible[i], jeu->getRessourceVisible(i), true, actif, "Ressource");
        majBoutonCarte(btnsDorureVisible[i],    jeu->getDorureVisible(i),    true, actif, "Dorure");
    }

    const CarteRessource* sommetRessource = jeu->getSommetPiocheRessource();
    majBoutonCarte(btnPiocheRessource, sommetRessource, false, actif, "Pioche Ressource");
    const unsigned int nbRes = jeu->getNbCartesRessource();
    lblNbPiocheRessource->setText(QString("Pioche (%1)").arg(nbRes));
    btnPiocheRessource->setToolTip(QString("Piocher la carte du dessus (%1 restante(s))").arg(nbRes));

    const CarteDorure* sommetDorure = jeu->getSommetPiocheDorure();
    majBoutonCarte(btnPiocheDorure, sommetDorure, false, actif, "Pioche Dorure");
    const unsigned int nbDor = jeu->getNbCartesDorure();
    lblNbPiocheDorure->setText(QString("Pioche (%1)").arg(nbDor));
    btnPiocheDorure->setToolTip(QString("Piocher la carte du dessus (%1 restante(s))").arg(nbDor));
}
