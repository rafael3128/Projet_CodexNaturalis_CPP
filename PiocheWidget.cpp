
#include "PiocheWidget.h"
#include "Jeu.h"
#include "cartes.h"

#include <QGridLayout>
#include <QVBoxLayout>


void majBoutonCarte(QPushButton* btn, const Carte* c, bool actif, const QString& libelle) {
    if (c) {
        const QString chemin = QString(":/cartes/recto/%1_recto.png").arg(c->getId());
        QPixmap pix(chemin);
        if (pix.isNull()) {
            qDebug() << "Image introuvable :" << chemin;
            btn->setIcon(QIcon());
            btn->setText(QString("%1 #%2").arg(libelle).arg(c->getId()));   // repli sur le texte
        } else {
            pix = pix.scaled(170, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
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

PiocheWidget::PiocheWidget(QWidget* parent)
    : QWidget(parent) {
    auto* mainLayout = new QVBoxLayout(this);
    auto* grid = new QGridLayout();

    lblEtat = new QLabel("Pioches", this);
    lblEtat->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(lblEtat);

    for (int i = 0; i < 2; ++i) {
        btnsRessourceVisible[i] = new QPushButton(this);
        btnsRessourceVisible[i]->setFixedSize(180, 123);
        grid->addWidget(btnsRessourceVisible[i], 0, i);

        btnsDorureVisible[i] = new QPushButton(this);
        btnsDorureVisible[i]->setFixedSize(180, 123);
        grid->addWidget(btnsDorureVisible[i], 1, i);
    }

    btnPiocheRessource = new QPushButton(this);
    btnPiocheRessource->setFixedSize(180, 130);
    grid->addWidget(btnPiocheRessource, 0, 2);

    btnPiocheDorure = new QPushButton(this);
    btnPiocheDorure->setFixedSize(180, 130);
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
        majBoutonCarte(btnsRessourceVisible[i], jeu->getRessourceVisible(i), actif, "Ressource");
        majBoutonCarte(btnsDorureVisible[i],    jeu->getDorureVisible(i),    actif, "Dorure");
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
