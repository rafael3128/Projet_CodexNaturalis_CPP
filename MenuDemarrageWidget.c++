// MenuDemarrageWidget.cpp
#include "MenuDemarrageWidget.h"

#include <QLabel>
#include <QVBoxLayout>

MenuDemarrageWidget::MenuDemarrageWidget(QWidget* parent)
    : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(16);

    auto* titre = new QLabel("CODEX NATURALIS", this);
    titre->setAlignment(Qt::AlignCenter);
    titre->setStyleSheet("font-size: 28px; font-weight: bold;");

    btnNouvellePartie = new QPushButton("Nouvelle partie", this);
    btnReprendre = new QPushButton("Reprendre la partie en cours", this);
    btnQuitter = new QPushButton("Quitter", this);

    btnNouvellePartie->setMinimumSize(240, 44);
    btnReprendre->setMinimumSize(240, 44);
    btnQuitter->setMinimumSize(240, 44);

    btnReprendre->setEnabled(false);

    layout->addWidget(titre);
    layout->addWidget(btnNouvellePartie);
    layout->addWidget(btnReprendre);
    layout->addWidget(btnQuitter);

    connect(btnNouvellePartie, &QPushButton::clicked, this, &MenuDemarrageWidget::nouvellePartieDemandee);
    connect(btnReprendre, &QPushButton::clicked, this, &MenuDemarrageWidget::reprendrePartieDemandee);
    connect(btnQuitter, &QPushButton::clicked, this, &MenuDemarrageWidget::quitterApplicationDemande);
}

void MenuDemarrageWidget::setPartieEnCoursDisponible(bool disponible) {
    btnReprendre->setEnabled(disponible);
}