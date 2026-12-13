
#include "PiocheWidget.h"
#include "Jeu.h"
#include "cartes.h"

#include <QGridLayout>
#include <QVBoxLayout>

PiocheWidget::PiocheWidget(QWidget* parent)
    : QWidget(parent) {
    auto* mainLayout = new QVBoxLayout(this);
    auto* grid = new QGridLayout();

    lblEtat = new QLabel("Pioches", this);
    lblEtat->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(lblEtat);

    for (int i = 0; i < 2; ++i) {
        btnsRessourceVisible[i] = new QPushButton(this);
        btnsRessourceVisible[i]->setMinimumSize(130, 80);
        grid->addWidget(btnsRessourceVisible[i], 0, i);

        btnsDorureVisible[i] = new QPushButton(this);
        btnsDorureVisible[i]->setMinimumSize(130, 80);
        grid->addWidget(btnsDorureVisible[i], 1, i);
    }

    btnPiocheRessource = new QPushButton(this);
    btnPiocheRessource->setMinimumSize(150, 80);
    grid->addWidget(btnPiocheRessource, 0, 2);

    btnPiocheDorure = new QPushButton(this);
    btnPiocheDorure->setMinimumSize(150, 80);
    grid->addWidget(btnPiocheDorure, 1, 2);

    mainLayout->addLayout(grid);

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
        Carte* r = jeu->getRessourceVisible(i);
        btnsRessourceVisible[i]->setText(
            r ? QString("Ressource #%1").arg(r->getId()) : "Vide"
        );
        btnsRessourceVisible[i]->setEnabled(actif && r != nullptr);

        Carte* d = jeu->getDorureVisible(i);
        btnsDorureVisible[i]->setText(
            d ? QString("Dorure #%1").arg(d->getId()) : "Vide"
        );
        btnsDorureVisible[i]->setEnabled(actif && d != nullptr);
    }

    btnPiocheRessource->setText(
        QString("Pioche Ressource\n(%1 restantes)").arg(jeu->getNbCartesRessource())
    );
    btnPiocheRessource->setEnabled(actif && !jeu->ressourcesVides());

    btnPiocheDorure->setText(
        QString("Pioche Dorure\n(%1 restantes)").arg(jeu->getNbCartesDorure())
    );
    btnPiocheDorure->setEnabled(actif && !jeu->doruresVides());
}
