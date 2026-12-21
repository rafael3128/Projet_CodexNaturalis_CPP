#include "FenetrePrincipale.h"

#include "MenuDemarrageWidget.h"
#include "PiocheWidget.h"
#include "PisteScoreGraphique.h"
#include "PlateauGraphique.h"
#include "RessourcesTyborWidget.h"
#include "cartesgraphiques.h"
#include "cartes.h"

#include <QApplication>
#include <QByteArray>
#include <QCheckBox>
#include <QComboBox>
#include <QDrag>
#include <QEvent>
#include <QIcon>
#include <QMimeData>
#include <QMouseEvent>
#include <QSignalBlocker>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QSize>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>
#include <array>
#include <iterator>
#include <sstream>

namespace {
    constexpr int largeurCadreObjectifJeu = 112;
    constexpr int hauteurCadreObjectifJeu = 76;
    constexpr int largeurImageObjectifJeu = 104;
    constexpr int hauteurImageObjectifJeu = 68;

    QString nomCouleurPionQt(CouleurPion c) {
        switch (c) {
            case CouleurPion::Rouge:  return "Rouge";
            case CouleurPion::Bleu:   return "Bleu";
            case CouleurPion::Vert:   return "Vert";
            case CouleurPion::Violet: return "Violet";
        }
        return "Inconnu";
    }

    QPixmap chargerImageObjectif(const CarteObjectif* obj, int largeur, int hauteur) {
        if (obj == nullptr) {
            return {};
        }
        const QString chemin = QString(":/cartes/recto/%1_recto.png").arg(obj->getId());
        QPixmap pix(chemin);
        if (pix.isNull()) {
            return {};
        }
        return pix.scaled(largeur, hauteur, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    }
}

FenetrePrincipale::FenetrePrincipale(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Codex Naturalis");
    resize(1440, 920);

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

    // Index 3 : Choix de l'objectif secret (tour par tour)
    pageChoixObjectif = new QWidget(pileEcrans);
    auto* layoutObj = new QVBoxLayout(pageChoixObjectif);
    layoutObj->setAlignment(Qt::AlignCenter);
    layoutObj->setSpacing(16);

    lblTitreChoixObjectif = new QLabel("Choix de l'objectif secret", pageChoixObjectif);
    lblTitreChoixObjectif->setStyleSheet("font-size: 22px; font-weight: bold;");
    lblTitreChoixObjectif->setAlignment(Qt::AlignCenter);

    auto* lblCommunsTitre = new QLabel("Objectifs communs de la partie :", pageChoixObjectif);
    lblCommunsTitre->setStyleSheet("font-size: 16px; font-weight: bold;");
    lblCommunsTitre->setAlignment(Qt::AlignCenter);

    auto* layoutCommuns = new QHBoxLayout();
    layoutCommuns->setAlignment(Qt::AlignCenter);
    layoutCommuns->setSpacing(20);
    for (int i = 0; i < 2; ++i) {
        auto* lblImg = new QLabel(pageChoixObjectif);
        lblImg->setFixedSize(220, 150);
        lblImg->setAlignment(Qt::AlignCenter);
        lblImg->setStyleSheet("border: 1px solid #888; border-radius: 8px; background: #1e1e1e;");
        lblObjectifsCommunsImg[static_cast<std::size_t>(i)] = lblImg;
        layoutCommuns->addWidget(lblImg);
    }

    auto* lblSecretTitre = new QLabel("Cliquez sur l'objectif secret que vous souhaitez garder :", pageChoixObjectif);
    lblSecretTitre->setStyleSheet("font-size: 16px; font-weight: bold;");
    lblSecretTitre->setAlignment(Qt::AlignCenter);

    auto* layoutSecrets = new QHBoxLayout();
    layoutSecrets->setAlignment(Qt::AlignCenter);
    layoutSecrets->setSpacing(24);
    for (int i = 0; i < 2; ++i) {
        auto* btn = new QPushButton(pageChoixObjectif);
        btn->setFixedSize(260, 185);
        btn->setIconSize(QSize(240, 165));
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(
            "QPushButton { border: 2px solid #888; border-radius: 10px; background: #1e1e1e; padding: 6px; }"
            "QPushButton:hover { border: 3px solid #f0c040; }"
        );
        btnsObjectifSecret[static_cast<std::size_t>(i)] = btn;
        layoutSecrets->addWidget(btn);

        connect(btn, &QPushButton::clicked, this, [this, i]() {
            choisirObjectifSecret(i);
        });
    }

    layoutObj->addWidget(lblTitreChoixObjectif);
    layoutObj->addWidget(lblCommunsTitre);
    layoutObj->addLayout(layoutCommuns);
    layoutObj->addSpacing(12);
    layoutObj->addWidget(lblSecretTitre);
    layoutObj->addLayout(layoutSecrets);
    pileEcrans->addWidget(pageChoixObjectif);

    // Index 4 : Vue de jeu
    pageJeu = new QWidget(pileEcrans);
    auto* layoutJeu = new QVBoxLayout(pageJeu);
    layoutJeu->setContentsMargins(10, 8, 10, 8);
    layoutJeu->setSpacing(6);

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

    auto* zoneObjectifs = new QHBoxLayout();
    zoneObjectifs->setSpacing(10);

    auto* lblCommunsJeuTitre = new QLabel("Objectifs communs :", pageJeu);
    lblCommunsJeuTitre->setStyleSheet("font-weight: bold;");
    zoneObjectifs->addWidget(lblCommunsJeuTitre);

    for (int i = 0; i < 2; ++i) {
        auto* lblImg = new QLabel(pageJeu);
        lblImg->setFixedSize(largeurCadreObjectifJeu, hauteurCadreObjectifJeu);
        lblImg->setAlignment(Qt::AlignCenter);
        lblImg->setStyleSheet("border: 1px solid #888; border-radius: 6px; background: #1e1e1e;");
        lblObjectifsCommunsJeu[static_cast<std::size_t>(i)] = lblImg;
        zoneObjectifs->addWidget(lblImg);
    }

    zoneObjectifs->addSpacing(16);

    auto* lblSecretJeuTitre = new QLabel("Objectif secret :", pageJeu);
    lblSecretJeuTitre->setStyleSheet("font-weight: bold;");
    zoneObjectifs->addWidget(lblSecretJeuTitre);

    lblObjectifSecretJeu = new QLabel(pageJeu);
    lblObjectifSecretJeu->setFixedSize(largeurCadreObjectifJeu, hauteurCadreObjectifJeu);
    lblObjectifSecretJeu->setAlignment(Qt::AlignCenter);
    lblObjectifSecretJeu->setStyleSheet("border: 2px solid #f0c040; border-radius: 6px; background: #1e1e1e;");
    zoneObjectifs->addWidget(lblObjectifSecretJeu);

    zoneObjectifs->addStretch();
    zoneObjectifs->addWidget(new QLabel("Plateau affiché :", pageJeu));
    cmbPlateauJoueur = new QComboBox(pageJeu);
    cmbPlateauJoueur->setMinimumWidth(190);
    btnMonPlateau = new QPushButton("Revenir à mon plateau", pageJeu);
    zoneObjectifs->addWidget(cmbPlateauJoueur);
    zoneObjectifs->addWidget(btnMonPlateau);
    layoutJeu->addLayout(zoneObjectifs);

    // Zone centrale : grand plateau / piste à gauche, pioches à droite
    auto* zoneCentre = new QHBoxLayout();
    zoneCentre->setSpacing(10);

    auto* onglets = new QTabWidget(pageJeu);
    plateau = new PlateauGraphique(onglets);
    plateau->setToolTip("Sélectionnez une carte dans votre main, puis cliquez sur un emplacement vert.");
    pisteScoreGraphique = new PisteScoreGraphique(onglets);
    onglets->addTab(plateau, "Plateau");
    onglets->addTab(pisteScoreGraphique, "Piste de score");
    zoneCentre->addWidget(onglets, 1);

    piocheWidget = new PiocheWidget(pageJeu);
    zoneCentre->addWidget(piocheWidget, 0);
    layoutJeu->addLayout(zoneCentre, 1);

    // Zone basse : 3 grandes cartes de la main + Face Recto (+ ressources de Tybor en mode solo)
    auto* zoneMain = new QHBoxLayout();
    zoneMain->setSpacing(10);
    for (int i = 0; i < 3; ++i) {
        auto* btn = new QPushButton(pageJeu);
        btn->setIconSize(QSize(140, 94));
        btn->setFixedSize(152, 104);
        btn->setCheckable(true);
        btn->installEventFilter(this);
        btnsMain.push_back(btn);
        zoneMain->addWidget(btn);

        connect(btn, &QPushButton::clicked, this, [this, i]() {
            selectionnerCarteMain(i);
        });
    }

    chkRecto = new QCheckBox("Face Recto", pageJeu);
    chkRecto->setChecked(true);
    connect(chkRecto, &QCheckBox::toggled, this, &FenetrePrincipale::rafraichirInterface);

    zoneMain->addSpacing(12);
    zoneMain->addWidget(chkRecto);
    zoneMain->addSpacing(16);
    ressourcesTyborWidget = new RessourcesTyborWidget(pageJeu);
    zoneMain->addWidget(ressourcesTyborWidget);
    zoneMain->addStretch();
    layoutJeu->addLayout(zoneMain);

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
    connect(plateau, &PlateauGraphique::caseSelectionnee, this, [this](int x, int y) {
        const Jeu* jeu = controleur.getJeu();
        if (phaseTour == PhaseTour::PoserCarte
            && jeu != nullptr
            && indexPlateauAffiche == jeu->getIndexJoueurCourant()) {
            poserCarteSelectionnee(x, y);
        }
    });
    connect(plateau, &PlateauGraphique::carteDeposee, this, [this](int indexCarte, int x, int y) {
        const Jeu* jeu = controleur.getJeu();
        if (phaseTour != PhaseTour::PoserCarte
            || jeu == nullptr
            || indexPlateauAffiche != jeu->getIndexJoueurCourant()
            || indexCarte < 0
            || indexCarte >= static_cast<int>(btnsMain.size())
            || !btnsMain[static_cast<std::size_t>(indexCarte)]->isEnabled()) {
            return;
        }

        selectionnerCarteMain(indexCarte);
        poserCarteSelectionnee(x, y);
    });
    connect(piocheWidget, &PiocheWidget::cartePiochee,
            this, &FenetrePrincipale::onCartePiochee);
    connect(cmbPlateauJoueur, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &FenetrePrincipale::onPlateauJoueurChange);
    connect(btnMonPlateau, &QPushButton::clicked,
        this, &FenetrePrincipale::revenirSurMonPlateau);

    afficherMenuAccueil();
}

bool FenetrePrincipale::eventFilter(QObject* watched, QEvent* event) {
    auto* button = qobject_cast<QPushButton*>(watched);
    const auto buttonIt = std::find(btnsMain.begin(), btnsMain.end(), button);
    if (buttonIt == btnsMain.end()) {
        return QMainWindow::eventFilter(watched, event);
    }

    if (event->type() != QEvent::MouseButtonPress
        && event->type() != QEvent::MouseMove
        && event->type() != QEvent::MouseButtonRelease) {
        return QMainWindow::eventFilter(watched, event);
    }

    const int index = static_cast<int>(std::distance(btnsMain.begin(), buttonIt));
    auto* mouseEvent = static_cast<QMouseEvent*>(event);

    if (event->type() == QEvent::MouseButtonPress) {
        indexCarteEnCoursGlissement = -1;
        const Jeu* jeu = controleur.getJeu();
        if (mouseEvent->button() == Qt::LeftButton
            && button->isEnabled()
            && phaseTour == PhaseTour::PoserCarte
            && jeu != nullptr
            && indexPlateauAffiche == jeu->getIndexJoueurCourant()) {
            indexCarteEnCoursGlissement = index;
            positionAppuiCarte = mouseEvent->position().toPoint();
            selectionnerCarteMain(index);
        }
    } else if (event->type() == QEvent::MouseMove
        && indexCarteEnCoursGlissement == index
        && (mouseEvent->buttons() & Qt::LeftButton)
        && (mouseEvent->position().toPoint() - positionAppuiCarte).manhattanLength()
            >= QApplication::startDragDistance()) {
        QDrag drag(button);
        auto* mimeData = new QMimeData();
        mimeData->setData(
            QByteArray(PlateauGraphique::mimeTypeCarteMain),
            QByteArray::number(index)
        );
        drag.setMimeData(mimeData);

        const QPixmap pixmap = button->icon().pixmap(button->iconSize());
        if (!pixmap.isNull()) {
            drag.setPixmap(pixmap);
            drag.setHotSpot(QPoint(pixmap.width() / 2, pixmap.height() / 2));
        }

        drag.exec(Qt::MoveAction);
        indexCarteEnCoursGlissement = -1;
        return true;
    } else if (event->type() == QEvent::MouseButtonRelease
        && mouseEvent->button() == Qt::LeftButton) {
        indexCarteEnCoursGlissement = -1;
    }

    return QMainWindow::eventFilter(watched, event);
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
    plateau->reinitialiser();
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
    indexJoueurChoixObjectif = 0;
    suivreJoueurCourant = true;
    indexPlateauAffiche = 0;
    objectifsSecretsProposes = { nullptr, nullptr };

    preparerEcranChoixObjectif();
}

void FenetrePrincipale::preparerEcranChoixObjectif() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr) {
        afficherMenuAccueil();
        return;
    }

    if (indexJoueurChoixObjectif >= jeu->getNbJoueurs()) {
        menuAccueil->setPartieEnCoursDisponible(true);
        afficherVueJeu();
        return;
    }

    // Masquer les objectifs secrets du joueur précédent avant le passage de tour
    for (QPushButton* btn : btnsObjectifSecret) {
        btn->setIcon(QIcon());
        btn->setText("");
    }

    const Joueur& joueur = jeu->getJoueur(indexJoueurChoixObjectif);

    if (jeu->getNbJoueurs() > 1) {
        QMessageBox::information(
            this,
            "Choix de l'objectif secret",
            QString("C'est au tour de %1 de choisir son objectif secret.\n\n"
                    "Les autres joueurs sont priés de ne pas regarder l'écran.")
                .arg(QString::fromStdString(joueur.getNom()))
        );
    }

    lblTitreChoixObjectif->setText(
        QString("Choix de l'objectif secret — %1 (%2 / %3)")
            .arg(QString::fromStdString(joueur.getNom()))
            .arg(indexJoueurChoixObjectif + 1)
            .arg(jeu->getNbJoueurs())
    );

    // Affichage des 2 objectifs communs
    for (unsigned int k = 0; k < 2; ++k) {
        QLabel* lbl = lblObjectifsCommunsImg[k];
        const CarteObjectif* objCommun = (k < jeu->getNbObjectifsCommuns())
            ? jeu->getObjectifCommun(k)
            : nullptr;
        QPixmap pix = chargerImageObjectif(objCommun, 210, 140);
        if (!pix.isNull()) {
            lbl->setPixmap(pix);
        } else {
            lbl->setText(objCommun ? QString("Objectif #%1").arg(objCommun->getId()) : "Aucun");
        }
    }

    // Pioche de 2 objectifs secrets proposés au joueur courant
    objectifsSecretsProposes = { nullptr, nullptr };
    try {
        for (std::size_t i = 0; i < 2; ++i) {
            objectifsSecretsProposes[i] = jeu->piocherObjectif();
            QPushButton* btn = btnsObjectifSecret[i];
            QPixmap pix = chargerImageObjectif(objectifsSecretsProposes[i], 240, 165);
            if (!pix.isNull()) {
                btn->setIcon(QIcon(pix));
                btn->setText("");
            } else {
                btn->setIcon(QIcon());
                btn->setText(QString("Objectif #%1").arg(objectifsSecretsProposes[i]->getId()));
            }
            btn->setToolTip(QString("Choisir l'objectif secret #%1").arg(objectifsSecretsProposes[i]->getId()));
        }
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        plateau->reinitialiser();
        controleur.terminerPartieQt();
        afficherMenuAccueil();
        return;
    }

    pileEcrans->setCurrentWidget(pageChoixObjectif);
}

void FenetrePrincipale::choisirObjectifSecret(int choix) {
    if (choix < 0 || choix > 1) {
        return;
    }
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr || indexJoueurChoixObjectif >= jeu->getNbJoueurs()) {
        return;
    }

    CarteObjectif* choisi = objectifsSecretsProposes[static_cast<std::size_t>(choix)];
    if (choisi == nullptr) {
        return;
    }

    try {
        jeu->getJoueur(indexJoueurChoixObjectif).getMain().ajouter_carte_objectif_secret(choisi);
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        return;
    }

    objectifsSecretsProposes = { nullptr, nullptr };
    ++indexJoueurChoixObjectif;
    preparerEcranChoixObjectif();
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

void FenetrePrincipale::selectionnerCarteMain(int index) {
    if (index < 0 || index >= static_cast<int>(btnsMain.size())) {
        return;
    }

    indexCarteSelectionnee = index;
    for (int i = 0; i < static_cast<int>(btnsMain.size()); ++i) {
        btnsMain[static_cast<std::size_t>(i)]->setChecked(i == index);
    }
}

void FenetrePrincipale::poserCarteSelectionnee(int x, int y) {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr || phaseTour != PhaseTour::PoserCarte || indexCarteSelectionnee < 0) {
        return;
    }

    const unsigned int idxJoueur = jeu->getIndexJoueurCourant();
    try {
        controleur.actionPoserCarte(
            idxJoueur,
            indexCarteSelectionnee,
            x,
            y,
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

void FenetrePrincipale::onPlateauJoueurChange(int index) {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr || index < 0 || static_cast<unsigned int>(index) >= jeu->getNbJoueurs()) {
        return;
    }
    indexPlateauAffiche = static_cast<unsigned int>(index);
    suivreJoueurCourant = (indexPlateauAffiche == jeu->getIndexJoueurCourant());
    rafraichirInterface();
}

void FenetrePrincipale::revenirSurMonPlateau() {
    suivreJoueurCourant = true;
    rafraichirInterface();
}

void FenetrePrincipale::afficherFinDePartie() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr) return;

    std::ostringstream oss;
    try {
        oss << "=== SCORES FINAUX ===\n\n";

        if (controleur.estModeSolo() && controleur.getTybor() != nullptr) {
            Joueur& humain = jeu->getJoueur(0);
            const int scoreBase = humain.getScore();
            const int scoreHumain = humain.calculScoreFinal();
            const int bonusObj = scoreHumain - scoreBase;
            const int scoreTybor = static_cast<int>(controleur.getTybor()->getScore());

            oss << humain.getNom() << " : " << scoreHumain << " pts"
                << " (" << scoreBase << " + " << bonusObj << " pts d'objectifs)\n";
            oss << "Tybor Kwelein : " << scoreTybor << " pts (aucun objectif final)\n\n";

            if (scoreHumain > scoreTybor) {
                oss << "Vainqueur : " << humain.getNom() << " bat Tybor Kwelein !";
            } else if (scoreHumain < scoreTybor) {
                oss << "Vainqueur : Tybor Kwelein remporte la partie !";
            } else {
                oss << "Égalité parfaite (" << scoreHumain << " pts partout) !";
            }
        } else {
            std::vector<std::pair<std::string, int>> scoresFinaux;
            int meilleurScore = -1;

            for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
                Joueur& j = jeu->getJoueur(i);
                const int scoreBase = j.getScore();
                const int scoreFinal = j.calculScoreFinal();
                const int bonusObj = scoreFinal - scoreBase;
                oss << j.getNom() << " : " << scoreFinal << " pts"
                    << " (" << scoreBase << " + " << bonusObj << " pts d'objectifs)\n";
                scoresFinaux.push_back({ j.getNom(), scoreFinal });
                if (scoreFinal > meilleurScore) {
                    meilleurScore = scoreFinal;
                }
            }

            std::vector<std::string> gagnants;
            for (const auto& [nom, score] : scoresFinaux) {
                if (score == meilleurScore) {
                    gagnants.push_back(nom);
                }
            }

            oss << "\n";
            if (gagnants.size() == 1) {
                oss << "Vainqueur : " << gagnants[0]
                    << " avec " << meilleurScore << " points !";
            } else if (gagnants.size() > 1) {
                oss << "Égalité entre ";
                for (std::size_t i = 0; i < gagnants.size(); ++i) {
                    if (i > 0) oss << ", ";
                    oss << gagnants[i];
                }
                oss << " avec " << meilleurScore << " points !";
            }
        }
    } catch (const ExceptionGrave& e) {
        QMessageBox::critical(this, "Erreur critique", QString::fromStdString(e.getMessage()));
        plateau->reinitialiser();
        controleur.terminerPartieQt();
        phaseTour = PhaseTour::PoserCarte;
        suivreJoueurCourant = true;
        indexPlateauAffiche = 0;
        afficherMenuAccueil();
        return;
    }

    QMessageBox::information(this, "Fin de partie", QString::fromStdString(oss.str()));

    plateau->reinitialiser();
    controleur.terminerPartieQt();
    phaseTour = PhaseTour::PoserCarte;
    suivreJoueurCourant = true;
    indexPlateauAffiche = 0;
    afficherMenuAccueil();
}

void FenetrePrincipale::rafraichirInterface() {
    Jeu* jeu = controleur.getJeu();
    if (jeu == nullptr) return;

    const unsigned int idxCourant = jeu->getIndexJoueurCourant();
    if (suivreJoueurCourant || indexPlateauAffiche >= jeu->getNbJoueurs()) {
        indexPlateauAffiche = idxCourant;
        suivreJoueurCourant = true;
    }

    const Joueur& courant = jeu->getJoueurCourant();
    Joueur& joueurAffiche = jeu->getJoueur(indexPlateauAffiche);
    const bool vueAdverse = (indexPlateauAffiche != idxCourant);

    QString phaseTxt = (phaseTour == PhaseTour::PiocherCarte)
        ? "Phase : Piocher une carte"
        : "Phase : Poser une carte";

    std::size_t nbCartesPlateau = 0;
    for (const CarteCoins* c : courant.getPlateau()) {
        if (c != nullptr) ++nbCartesPlateau;
    }
    const QString aideDepart = (phaseTour == PhaseTour::PoserCarte && nbCartesPlateau == 1)
        ? " — Cliquez sur la carte de départ pour la retourner, puis cliquez sur la case cible"
        : (phaseTour == PhaseTour::PoserCarte
            ? " — Glissez une carte sur le plateau ou sélectionnez-la puis cliquez sur une case"
            : "");

    const QString suffixeConsultation = vueAdverse
        ? QString(" — [Consultation : %1]").arg(QString::fromStdString(joueurAffiche.getNom()))
        : QString();

    lblTour->setText(
        QString("Tour de %1 (%2 pts) — %3%4%5%6")
        .arg(QString::fromStdString(courant.getNom()))
        .arg(courant.getScore())
        .arg(phaseTxt)
        .arg(aideDepart)
        .arg(jeu->estDernierTour() ? " [DERNIER TOUR]" : "")
        .arg(suffixeConsultation)
    );

    if (cmbPlateauJoueur != nullptr) {
        QSignalBlocker blocker(cmbPlateauJoueur);
        cmbPlateauJoueur->clear();
        for (unsigned int i = 0; i < jeu->getNbJoueurs(); ++i) {
            const Joueur& j = jeu->getJoueur(i);
            QString libelle = QString("%1 [%2]")
                .arg(QString::fromStdString(j.getNom()))
                .arg(QString::fromStdString(j.getPion().getCouleurString()));
            if (i == idxCourant) {
                libelle += " (à vous)";
            }
            cmbPlateauJoueur->addItem(libelle);
        }
        cmbPlateauJoueur->setCurrentIndex(static_cast<int>(indexPlateauAffiche));
    }
    if (btnMonPlateau != nullptr) {
        btnMonPlateau->setEnabled(vueAdverse);
    }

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
        ressourcesTyborWidget->setVisible(true);
        ressourcesTyborWidget->rafraichir(*controleur.getTybor());
    }
    else {
        ressourcesTyborWidget->setVisible(false);
    }
    lblInfosJoueurs->setText("Joueurs : " + infos.join(" | "));

    const auto& communs = courant.getMain().getCartesObjectifsCommuns();
    for (std::size_t k = 0; k < 2; ++k) {
        QLabel* lbl = lblObjectifsCommunsJeu[k];
        const CarteObjectif* obj = (k < communs.size()) ? communs[k] : nullptr;
        QPixmap pix = chargerImageObjectif(obj, largeurImageObjectifJeu, hauteurImageObjectifJeu);
        if (!pix.isNull()) {
            lbl->setPixmap(pix);
        }
        else {
            lbl->setText(obj ? QString("Commun #%1").arg(obj->getId()) : "Aucun");
        }
        if (obj != nullptr) {
            std::ostringstream tip;
            obj->afficher(-1, tip);
            lbl->setToolTip(QString::fromStdString(tip.str()));
        }
        else {
            lbl->setToolTip("");
        }
    }

    const CarteObjectif* secret = courant.getMain().getCarteObjectifSecret();
    QPixmap pixSecret = chargerImageObjectif(secret, largeurImageObjectifJeu, hauteurImageObjectifJeu);
    if (!pixSecret.isNull()) {
        lblObjectifSecretJeu->setPixmap(pixSecret);
    }
    else {
        lblObjectifSecretJeu->setText(secret ? QString("Secret #%1").arg(secret->getId()) : "Aucun");
    }
    if (secret != nullptr) {
        std::ostringstream tip;
        secret->afficher(-1, tip);
        lblObjectifSecretJeu->setToolTip(QString::fromStdString(tip.str()));
    }
    else {
        lblObjectifSecretJeu->setToolTip("");
    }

    plateau->rafraichir(
        joueurAffiche.getPlateau(),
        !vueAdverse && phaseTour == PhaseTour::PoserCarte
    );
    pisteScoreGraphique->rafraichir(
        jeu->getPisteScore(),
        *jeu,
        controleur.estModeSolo() ? controleur.getTybor() : nullptr
    );

    const Main& mainCourante = courant.getMain();
    if (mainCourante.getNbCarte() == 0) {
        indexCarteSelectionnee = -1;
    }
    else if (indexCarteSelectionnee < 0 || indexCarteSelectionnee >= mainCourante.getNbCarte()) {
        indexCarteSelectionnee = 0;
    }

    const bool peutPoser = (phaseTour == PhaseTour::PoserCarte && !vueAdverse && mainCourante.getNbCarte() > 0);
    for (int i = 0; i < static_cast<int>(btnsMain.size()); ++i) {
        QPushButton* btn = btnsMain[static_cast<std::size_t>(i)];
        if (i < mainCourante.getNbCarte() && mainCourante.getCarteMain()[i] != nullptr) {
            Carte* c = mainCourante.getCarteMain()[i];

            if (auto* cc = dynamic_cast<CarteCoins*>(c)) {
                btn->setIcon(QIcon(pixmapCarteCoins(cc, chkRecto->isChecked())));
                btn->setText("");
            }
            else {
                btn->setIcon(QIcon());
                btn->setText(QString("#%1").arg(c->getId()));
            }
            btn->setToolTip(QString("Carte #%1").arg(c->getId()));
            btn->setEnabled(peutPoser);
            btn->setChecked(i == indexCarteSelectionnee);
        }
        else {
            btn->setIcon(QIcon());
            btn->setText("(Vide)");
            btn->setToolTip(QString());
            btn->setEnabled(false);
            btn->setChecked(false);
        }
    }

    piocheWidget->rafraichir(jeu, phaseTour == PhaseTour::PiocherCarte);
}
