#include "FenetrePrincipale.h"

#include "MenuDemarrageWidget.h"
#include "PiocheWidget.h"
#include "PisteScoreGraphique.h"
#include "PlateauGraphique.h"

#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>
#include <array>
#include <sstream>

namespace {
    QString nomCouleurPionQt(CouleurPion c) {
        switch (c) {
            case CouleurPion::Rouge:  return "Rouge";
            case CouleurPion::Bleu:   return "Bleu";
            case CouleurPion::Vert:   return "Vert";
            case CouleurPion::Violet: return "Violet";
        }
        return "Inconnu";
    }
}

FenetrePrincipale::FenetrePrincipale(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Codex Naturalis");
    resize(1220, 820);

    pileEcrans = new QStackedWidget(this);

    // Index 0 : Menu principal
    menuAccueil = new MenuDemarrageWidget(pileEcrans);
    pileEcrans->addWidget(menuAccueil);

    // Index 1 : Configuration de partie (mode et nombre de joueurs)
    pageConfig = new QWidget(pileEcrans);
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
    spnNbJoueurs->setEnabled(false);

    auto* btnValiderConfig = new QPushButton("Suivant", pageConfig);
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

    // Index 2 : Saisie des informations de chaque joueur (nom + couleur restante)
    pageSaisieJoueur = new QWidget(pileEcrans);
    auto* layoutSaisie = new QVBoxLayout(pageSaisieJoueur);
    layoutSaisie->setAlignment(Qt::AlignCenter);
    layoutSaisie->setSpacing(10);

    constexpr int largeurChamp = 240;

    lblTitreSaisieJoueur = new QLabel("Joueur 1", pageSaisieJoueur);
    lblTitreSaisieJoueur->setStyleSheet("font-size: 22px; font-weight: bold;");
    lblTitreSaisieJoueur->setAlignment(Qt::AlignCenter);

    auto* lblNom = new QLabel("Nom du joueur :", pageSaisieJoueur);
    lblNom->setFixedWidth(largeurChamp);

    editNomJoueur = new QLineEdit(pageSaisieJoueur);
    editNomJoueur->setFixedSize(largeurChamp, 32);

    auto* lblCouleur = new QLabel("Couleur du pion (couleurs restantes) :", pageSaisieJoueur);
    lblCouleur->setFixedWidth(largeurChamp);

    cmbCouleurJoueur = new QComboBox(pageSaisieJoueur);
    cmbCouleurJoueur->setFixedSize(largeurChamp, 32);

    btnValiderJoueur = new QPushButton("Joueur suivant", pageSaisieJoueur);
    btnValiderJoueur->setFixedSize(largeurChamp, 38);

    auto* btnRetourSaisie = new QPushButton("Retour", pageSaisieJoueur);
    btnRetourSaisie->setFixedSize(largeurChamp, 38);

    layoutSaisie->addWidget(lblTitreSaisieJoueur, 0, Qt::AlignHCenter);
    layoutSaisie->addWidget(lblNom, 0, Qt::AlignHCenter);
    layoutSaisie->addWidget(editNomJoueur, 0, Qt::AlignHCenter);
    layoutSaisie->addWidget(lblCouleur, 0, Qt::AlignHCenter);
    layoutSaisie->addWidget(cmbCouleurJoueur, 0, Qt::AlignHCenter);
    layoutSaisie->addWidget(btnValiderJoueur, 0, Qt::AlignHCenter);
    layoutSaisie->addWidget(btnRetourSaisie, 0, Qt::AlignHCenter);
    pileEcrans->addWidget(pageSaisieJoueur);

    // Index 3 : Vue de jeu
    pageJeu = new QWidget(pileEcrans);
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
        auto* btn = new QPushButton(QString("Carte %1").arg(i), pageJeu);
        btn->setMinimumSize(170, 64);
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
            this, &FenetrePrincipale::commencerSaisieJoueurs);
    connect(btnValiderJoueur, &QPushButton::clicked,
            this, &FenetrePrincipale::validerJoueurCourant);
    connect(editNomJoueur, &QLineEdit::returnPressed,
            this, &FenetrePrincipale::validerJoueurCourant);
    connect(btnRetourSaisie, &QPushButton::clicked,
            this, &FenetrePrincipale::retourSaisieJoueur);
    connect(btnMenu, &QPushButton::clicked,
            this, &FenetrePrincipale::afficherMenuAccueil);
    connect(btnPoser, &QPushButton::clicked,
            this, &FenetrePrincipale::poserCarteSelectionnee);
    connect(piocheWidget, &PiocheWidget::cartePiochee,
            this, &FenetrePrincipale::onCartePiochee);

    afficherMenuAccueil();
}

void FenetrePrincipale::ouvrirConfigurationPartie() {
    pileEcrans->setCurrentWidget(pageConfig);
}

void FenetrePrincipale::commencerSaisieJoueurs() {
    configSolo = chkSolo->isChecked();
    configNiveau = static_cast<NiveauTybor>(cmbNiveauTybor->currentData().toInt());
    configNbJoueurs = configSolo ? 1 : spnNbJoueurs->value();

    specsEnCours.clear();
    if (configSolo) {
        // Violet est réservé à Tybor Kwelein en mode solo
        couleursRestantes = { CouleurPion::Rouge, CouleurPion::Bleu, CouleurPion::Vert };
    } else {
        couleursRestantes = { CouleurPion::Rouge, CouleurPion::Bleu, CouleurPion::Vert, CouleurPion::Violet };
    }

    preparerEcranSaisieJoueur();
    pileEcrans->setCurrentWidget(pageSaisieJoueur);
}

void FenetrePrincipale::preparerEcranSaisieJoueur() {
    const int numJoueur = static_cast<int>(specsEnCours.size()) + 1;

    if (configSolo) {
        lblTitreSaisieJoueur->setText("Configuration du joueur (Mode Solo)");
    } else {
        lblTitreSaisieJoueur->setText(
            QString("Joueur %1 / %2").arg(numJoueur).arg(configNbJoueurs)
        );
    }

    editNomJoueur->clear();
    editNomJoueur->setPlaceholderText(QString("Nom du joueur %1").arg(numJoueur));

    cmbCouleurJoueur->clear();
    for (CouleurPion couleur : couleursRestantes) {
        cmbCouleurJoueur->addItem(nomCouleurPionQt(couleur), static_cast<int>(couleur));
    }

    btnValiderJoueur->setText(
        (numJoueur == configNbJoueurs) ? "Commencer la partie" : "Joueur suivant"
    );

    editNomJoueur->setFocus();
}

void FenetrePrincipale::validerJoueurCourant() {
    const std::string nom = editNomJoueur->text().trimmed().toStdString();
    if (nom.empty()) {
        QMessageBox::warning(this, "Nom invalide", "Veuillez entrer un nom de joueur.");
        editNomJoueur->setFocus();
        return;
    }

    if (cmbCouleurJoueur->count() == 0) {
        QMessageBox::critical(this, "Erreur critique", "Aucune couleur de pion disponible.");
        return;
    }

    const auto couleurChoisie = static_cast<CouleurPion>(cmbCouleurJoueur->currentData().toInt());
    specsEnCours.push_back({ nom, couleurChoisie });

    couleursRestantes.erase(
        std::remove(couleursRestantes.begin(), couleursRestantes.end(), couleurChoisie),
        couleursRestantes.end()
    );

    if (static_cast<int>(specsEnCours.size()) < configNbJoueurs) {
        preparerEcranSaisieJoueur();
    } else {
        lancerPartieDepuisConfig();
    }
}

void FenetrePrincipale::retourSaisieJoueur() {
    if (specsEnCours.empty()) {
        pileEcrans->setCurrentWidget(pageConfig);
        return;
    }

    const auto dernier = specsEnCours.back();
    specsEnCours.pop_back();
    couleursRestantes.push_back(dernier.second);

    preparerEcranSaisieJoueur();
    editNomJoueur->setText(QString::fromStdString(dernier.first));
    const int idxCouleur = cmbCouleurJoueur->findData(static_cast<int>(dernier.second));
    if (idxCouleur >= 0) {
        cmbCouleurJoueur->setCurrentIndex(idxCouleur);
    }
}

void FenetrePrincipale::lancerPartieDepuisConfig() {
    try {
        controleur.preparerPartieQt(configSolo, configNiveau, specsEnCours);
    } catch (const ExceptionRetry& e) {
        QMessageBox::warning(this, "Configuration invalide", QString::fromStdString(e.getMessage()));
        retourSaisieJoueur();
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
    pileEcrans->setCurrentWidget(pageJeu);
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
            btn->setText(QString("#%1").arg(c->getId()));
            btn->setEnabled(phaseTour == PhaseTour::PoserCarte);
            btn->setChecked(i == indexCarteSelectionnee);
        } else {
            btn->setText("(Vide)");
            btn->setEnabled(false);
            btn->setChecked(false);
        }
    }

    btnPoser->setEnabled(phaseTour == PhaseTour::PoserCarte && mainCourante.getNbCarte() > 0);
    piocheWidget->rafraichir(jeu, phaseTour == PhaseTour::PiocherCarte);
}
