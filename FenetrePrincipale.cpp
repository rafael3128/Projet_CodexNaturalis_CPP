#include "FenetrePrincipale.h"

#include "MenuDemarrageWidget.h"
#include "PiocheWidget.h"
#include "PisteScoreGraphique.h"
#include "PlateauGraphique.h"
#include "cartesgraphiques.h"
#include "cartes.h"

#include <QIcon>
#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <array>
#include <sstream>

FenetrePrincipale::FenetrePrincipale(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Codex Naturalis");
    resize(1220, 820);

    pileEcrans = new QStackedWidget(this);

    // Index 0 : Menu principal
    menuAccueil = new MenuDemarrageWidget(pileEcrans);
    pileEcrans->addWidget(menuAccueil);

    // Index 1 : Configuration de partie
    auto* pageConfig = new QWidget(pileEcrans);
    auto* layoutConfig = new QVBoxLayout(pageConfig);
    layoutConfig->setAlignment(Qt::AlignCenter);

    auto* lblConfigTitre = new QLabel("Configuration de la partie", pageConfig);
    lblConfigTitre->setStyleSheet("font-size: 22px; font-weight: bold;");

    chkSolo = new QCheckBox("Mode Solo contre Tybor Kwelein", pageConfig);
    chkSolo->setChecked(true);

    cmbNiveauTybor = new QComboBox(pageConfig);
    cmbNiveauTybor->addItem("Facile", static_cast<int>(NiveauTybor::Facile));
    cmbNiveauTybor->addItem("Normal", static_cast<int>(NiveauTybor::Normal));
    cmbNiveauTybor->addItem("Difficile", static_cast<int>(NiveauTybor::Difficile));
    cmbNiveauTybor->setCurrentIndex(1);

    spnNbJoueurs = new QSpinBox(pageConfig);
    spnNbJoueurs->setRange(2, 4);
    spnNbJoueurs->setValue(2);

    auto* btnValiderConfig = new QPushButton("Commencer la partie", pageConfig);
    auto* btnAnnulerConfig = new QPushButton("Retour", pageConfig);

    layoutConfig->addWidget(lblConfigTitre);
    layoutConfig->addWidget(chkSolo);
    layoutConfig->addWidget(new QLabel("Difficulté Tybor :", pageConfig));
    layoutConfig->addWidget(cmbNiveauTybor);
    layoutConfig->addWidget(new QLabel("Nombre de joueurs (multijoueur) :", pageConfig));
    layoutConfig->addWidget(spnNbJoueurs);
    layoutConfig->addWidget(btnValiderConfig);
    layoutConfig->addWidget(btnAnnulerConfig);
    pileEcrans->addWidget(pageConfig);

    connect(chkSolo, &QCheckBox::toggled, this, [this](bool solo) {
        cmbNiveauTybor->setEnabled(solo);
        spnNbJoueurs->setEnabled(!solo);
    });

    // Index 2 : Vue de jeu
    auto* pageJeu = new QWidget(pileEcrans);
    auto* layoutJeu = new QVBoxLayout(pageJeu);

    auto* barreHaut = new QHBoxLayout();
    lblTour = new QLabel("En attente", pageJeu);
    lblTour->setStyleSheet("font-size: 16px; font-weight: bold;");
    auto* btnMenu = new QPushButton("Pause / Menu", pageJeu);
    barreHaut->addWidget(lblTour);
    barreHaut->addStretch();
    barreHaut->addWidget(btnMenu);
    layoutJeu->addLayout(barreHaut);

    lblInfosJoueurs = new QLabel(pageJeu);
    lblInfosJoueurs->setWordWrap(true);
    layoutJeu->addWidget(lblInfosJoueurs);

    lblObjectifs = new QLabel(pageJeu);
    lblObjectifs->setWordWrap(true);
    layoutJeu->addWidget(lblObjectifs);

    auto* onglets = new QTabWidget(pageJeu);
    plateau = new PlateauGraphique(onglets);
    pisteScoreGraphique = new PisteScoreGraphique(onglets);
    onglets->addTab(plateau, "Plateau");
    onglets->addTab(pisteScoreGraphique, "Piste de score");
    layoutJeu->addWidget(onglets, 1);


    // Main du joueur + placement
    auto* zoneMain = new QHBoxLayout();
    for (int i = 0; i < 3; ++i) {
        auto* btn = new QPushButton(pageJeu);
        btn->setIconSize(QSize(170, 120));
        btn->setMinimumSize(190, 140);
        btn->setCheckable(true);
        btnsMain.push_back(btn);
        zoneMain->addWidget(btn);

        connect(btn, &QPushButton::clicked, this, [this, i]() {
            indexCarteSelectionnee = i;
            for (int k = 0; k < static_cast<int>(btnsMain.size()); ++k) {
                btnsMain[k]->setChecked(k == i);
            }
        });
    }

    chkRecto = new QCheckBox("Face Recto", pageJeu);
    chkRecto->setChecked(true);
    connect(chkRecto, &QCheckBox::toggled, this, &FenetrePrincipale::rafraichirInterface);

    spnCoordX = new QSpinBox(pageJeu);
    spnCoordX->setRange(-20, 20);
    spnCoordY = new QSpinBox(pageJeu);
    spnCoordY->setRange(-20, 20);

    btnPoser = new QPushButton("Poser la carte", pageJeu);
    zoneMain->addWidget(chkRecto);
    zoneMain->addWidget(new QLabel("X:", pageJeu));
    zoneMain->addWidget(spnCoordX);
    zoneMain->addWidget(new QLabel("Y:", pageJeu));
    zoneMain->addWidget(spnCoordY);
    zoneMain->addWidget(btnPoser);
    layoutJeu->addLayout(zoneMain);

    piocheWidget = new PiocheWidget(pageJeu);
    layoutJeu->addWidget(piocheWidget);

    pileEcrans->addWidget(pageJeu);
    setCentralWidget(pileEcrans);

    // Connexions
    connect(menuAccueil, &MenuDemarrageWidget::nouvellePartieDemandee,
            this, &FenetrePrincipale::ouvrirConfigurationPartie);
    connect(menuAccueil, &MenuDemarrageWidget::reprendrePartieDemandee,
            this, &FenetrePrincipale::afficherVueJeu);
    connect(menuAccueil, &MenuDemarrageWidget::quitterApplicationDemande,
            this, &QMainWindow::close);

    connect(btnAnnulerConfig, &QPushButton::clicked,
            this, &FenetrePrincipale::afficherMenuAccueil);
    connect(btnValiderConfig, &QPushButton::clicked,
            this, &FenetrePrincipale::lancerPartieDepuisConfig);
    connect(btnMenu, &QPushButton::clicked,
            this, &FenetrePrincipale::afficherMenuAccueil);
    connect(btnPoser, &QPushButton::clicked,
            this, &FenetrePrincipale::poserCarteSelectionnee);
    connect(piocheWidget, &PiocheWidget::cartePiochee,
            this, &FenetrePrincipale::onCartePiochee);

    afficherMenuAccueil();
}

void FenetrePrincipale::ouvrirConfigurationPartie() {
    pileEcrans->setCurrentIndex(1);
}

void FenetrePrincipale::lancerPartieDepuisConfig() {
    const bool solo = chkSolo->isChecked();
    const auto niveau = static_cast<NiveauTybor>(cmbNiveauTybor->currentData().toInt());

    std::vector<std::pair<std::string, CouleurPion>> specs;
    const std::array<CouleurPion, 4> couleurs = {
        CouleurPion::Rouge, CouleurPion::Bleu, CouleurPion::Vert, CouleurPion::Violet
    };

    const int nb = solo ? 1 : spnNbJoueurs->value();
    for (int i = 0; i < nb; ++i) {
        specs.push_back({
            (solo ? "Joueur" : ("Joueur " + std::to_string(i + 1))),
            couleurs[static_cast<std::size_t>(i)]
        });
    }

    try {
        controleur.preparerPartieQt(solo, niveau, specs);
    } catch (const ExceptionRetry& e) {
        QMessageBox::warning(this, "Configuration invalide", QString::fromStdString(e.getMessage()));
        return;
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        return;
    }
    phaseTour = PhaseTour::PoserCarte;
    indexCarteSelectionnee = 0;
    menuAccueil->setPartieEnCoursDisponible(true);

    rafraichirInterface();
    afficherVueJeu();
}

void FenetrePrincipale::afficherMenuAccueil() {
    menuAccueil->setPartieEnCoursDisponible(controleur.aPartieEnCours());
    pileEcrans->setCurrentWidget(menuAccueil);
}

void FenetrePrincipale::afficherVueJeu() {
    if (!controleur.aPartieEnCours()) {
        afficherMenuAccueil();
        return;
    }
    rafraichirInterface();
    pileEcrans->setCurrentIndex(2);
}

void FenetrePrincipale::poserCarteSelectionnee() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr || phaseTour != PhaseTour::PoserCarte) {
        return;
    }

    const unsigned int idxJoueur = jeu->getIndexJoueurCourant();
    try {
        controleur.actionPoserCarte(
            idxJoueur,
            indexCarteSelectionnee,
            spnCoordX->value(),
            spnCoordY->value(),
            chkRecto->isChecked()
        );
    } catch (const ExceptionRetry& e) {
        QMessageBox::warning(this, "Placement invalide", QString::fromStdString(e.getMessage()));
        return;
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        return;
    }

    if (jeu->aucuneCarteAPiocher()) {
        executerTourTyborEtSuivant();
    } else {
        phaseTour = PhaseTour::PiocherCarte;
        rafraichirInterface();
    }
}

void FenetrePrincipale::onCartePiochee(int choixPioche) {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr || phaseTour != PhaseTour::PiocherCarte) {
        return;
    }

    const unsigned int idxJoueur = jeu->getIndexJoueurCourant();
    try {
        controleur.actionPiocher(idxJoueur, choixPioche);
    } catch (const ExceptionRetry& e) {
        QMessageBox::warning(this, "Pioche impossible", QString::fromStdString(e.getMessage()));
        return;
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        return;
    }

    executerTourTyborEtSuivant();
}

void FenetrePrincipale::executerTourTyborEtSuivant() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr) return;

    try {
        if (!jeu->estTerminee() && controleur.estModeSolo() && controleur.getTybor() != nullptr) {
            controleur.getTybor()->jouerTour(*jeu);
        }

        if (!jeu->estTerminee()) {
            jeu->changerJoueurCourant();
        }
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        return;
    }

    if (jeu->estTerminee()) {
        phaseTour = PhaseTour::Terminee;
        rafraichirInterface();
        afficherFinDePartie();
        return;
    }

    phaseTour = PhaseTour::PoserCarte;
    indexCarteSelectionnee = 0;
    rafraichirInterface();
}

void FenetrePrincipale::afficherFinDePartie() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr) return;

    std::ostringstream oss;
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        Joueur& j = jeu->getJoueur(i);
        oss << j.getNom() << " : " << j.calculScoreFinal() << " pts\n";
    }
    if (controleur.estModeSolo() && controleur.getTybor() != nullptr) {
        oss << "Tybor Kwelein : " << controleur.getTybor()->getScore() << " pts\n";
    }

    QMessageBox::information(this, "Fin de partie", QString::fromStdString(oss.str()));
    controleur.terminerPartieQt();
    phaseTour = PhaseTour::PoserCarte;
    afficherMenuAccueil();
}

void FenetrePrincipale::rafraichirInterface() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr) return;

    const Joueur& courant = jeu->getJoueurCourant();
    QString phaseTxt = (phaseTour == PhaseTour::PiocherCarte)
        ? "Phase : Piocher une carte"
        : "Phase : Poser une carte";

    lblTour->setText(
        QString("Tour de %1 (%2 pts) — %3%4")
            .arg(QString::fromStdString(courant.getNom()))
            .arg(courant.getScore())
            .arg(phaseTxt)
            .arg(jeu->estDernierTour() ? " [DERNIER TOUR]" : "")
    );

    QStringList infos;
    for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
        const Joueur& j = jeu->getJoueur(i);
        infos << QString("%1 [%2]: %3 pts")
                     .arg(QString::fromStdString(j.getNom()))
                     .arg(QString::fromStdString(j.getPion().getCouleurString()))
                     .arg(j.getScore());
    }
    if (controleur.estModeSolo() && controleur.getTybor() != nullptr) {
        infos << QString("Tybor: %1 pts").arg(controleur.getTybor()->getScore());
    }
    lblInfosJoueurs->setText("Joueurs : " + infos.join(" | "));

    std::ostringstream objOss;
    if (const CarteObjectif* secret = courant.getMain().getCarteObjectifSecret()) {
        objOss << "Objectif secret : ";
        secret->afficher(-1, objOss);
    }
    objOss << "Objectifs communs : ";
    for (const CarteObjectif* c : courant.getMain().getCartesObjectifsCommuns()) {
        if (c) c->afficher(-1, objOss);
    }
    lblObjectifs->setText(QString::fromStdString(objOss.str()));

    plateau->rafraichir(courant.getPlateau());
    pisteScoreGraphique->rafraichir(jeu->getPisteScore());

    const Main& mainCourante = courant.getMain();
    for (int i = 0; i < static_cast<int>(btnsMain.size()); ++i) {
        QPushButton* btn = btnsMain[static_cast<std::size_t>(i)];
        if (i < mainCourante.getNbCarte() && mainCourante.getCarteMain()[i] != nullptr) {
            Carte* c = mainCourante.getCarteMain()[i];

            if (auto* cc = dynamic_cast<CarteCoins*>(c)) {
                btn->setIcon(QIcon(pixmapCarteCoins(cc, chkRecto->isChecked())));
                btn->setText("");
            } else {
                btn->setIcon(QIcon());
                btn->setText(QString("#%1").arg(c->getId()));
            }
            btn->setToolTip(QString("Carte #%1").arg(c->getId()));
            btn->setEnabled(phaseTour == PhaseTour::PoserCarte);
            btn->setChecked(i == indexCarteSelectionnee);
        } else {
            btn->setIcon(QIcon());
            btn->setText("(Vide)");
            btn->setToolTip(QString());
            btn->setEnabled(false);
            btn->setChecked(false);
        }
    }

    btnPoser->setEnabled(phaseTour == PhaseTour::PoserCarte && mainCourante.getNbCarte() > 0);
    piocheWidget->rafraichir(jeu, phaseTour == PhaseTour::PiocherCarte);
}
