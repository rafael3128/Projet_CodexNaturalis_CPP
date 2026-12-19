#include "FenetrePrincipale.h"

#include "MenuDemarrageWidget.h"
#include "PiocheWidget.h"
#include "PisteScoreGraphique.h"
#include "PlateauGraphique.h"

#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

FenetrePrincipale::FenetrePrincipale(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Codex Naturalis");
    resize(1100, 760);

    pileEcrans = new QStackedWidget(this);

    // Page 0 : Menu de démarrage
    menuAccueil = new MenuDemarrageWidget(pileEcrans);
    pileEcrans->addWidget(menuAccueil);

    // Page 1 : Vue de jeu
    auto* pageJeu = new QWidget(pileEcrans);
    auto* layoutJeu = new QVBoxLayout(pageJeu);

    auto* barreSuperieure = new QHBoxLayout();
    auto* titre = new QLabel("Codex Naturalis — Plateau", pageJeu);
    titre->setStyleSheet("font-size: 16px; font-weight: bold;");
    auto* btnRetourMenu = new QPushButton("Menu principal", pageJeu);
    barreSuperieure->addWidget(titre);
    barreSuperieure->addStretch();
    barreSuperieure->addWidget(btnRetourMenu);
    layoutJeu->addLayout(barreSuperieure);

    auto* onglets = new QTabWidget(pageJeu);
    plateau = new PlateauGraphique(onglets);
    pisteScoreGraphique = new PisteScoreGraphique(onglets);
    onglets->addTab(plateau, "Plateau");
    onglets->addTab(pisteScoreGraphique, "Piste de score");
    layoutJeu->addWidget(onglets, 1);

    piocheWidget = new PiocheWidget(pageJeu);
    piocheWidget->setEnabled(false); // Actif une fois la boucle du point 5 branchée
    layoutJeu->addWidget(piocheWidget);

    pileEcrans->addWidget(pageJeu);

    setCentralWidget(pileEcrans);

    // Connexions de navigation
    connect(menuAccueil, &MenuDemarrageWidget::nouvellePartieDemandee,
            this, &FenetrePrincipale::demarrerNouvellePartiePlaceholder);
    connect(menuAccueil, &MenuDemarrageWidget::reprendrePartieDemandee,
            this, &FenetrePrincipale::afficherVueJeu);
    connect(menuAccueil, &MenuDemarrageWidget::quitterApplicationDemande,
            this, &QMainWindow::close);
    connect(btnRetourMenu, &QPushButton::clicked,
            this, &FenetrePrincipale::afficherMenuAccueil);

    afficherMenuAccueil();
}

void FenetrePrincipale::afficherMenuAccueil() {
    pileEcrans->setCurrentWidget(menuAccueil);
}

void FenetrePrincipale::afficherVueJeu() {
    pileEcrans->setCurrentIndex(1);
}

void FenetrePrincipale::demarrerNouvellePartiePlaceholder() {
    menuAccueil->setPartieEnCoursDisponible(true);
    afficherVueJeu();
    QMessageBox::information(
        this,
        "Nouvelle partie",
        "Transition UI prête. Le branchement réel avec Controleur/Jeu arrive à l'étape 5."
    );
}
