#pragma once

#include <QMainWindow>
#include <vector>
#include "Controleur.h"

class QStackedWidget;
class QLabel;
class QPushButton;
class QComboBox;
class QSpinBox;
class QCheckBox;
class MenuDemarrageWidget;
class PlateauGraphique;
class PiocheWidget;
class PisteScoreGraphique;

class FenetrePrincipale : public QMainWindow {
    Q_OBJECT

public:
    explicit FenetrePrincipale(QWidget* parent = nullptr);

private slots:
    void ouvrirConfigurationPartie();
    void lancerPartieDepuisConfig();
    void afficherMenuAccueil();
    void afficherVueJeu();

    void poserCarteSelectionnee();
    void onCartePiochee(int choixPioche);

private:
    enum class PhaseTour {
        PoserCarte,
        PiocherCarte,
        Terminee
    };

    void rafraichirInterface();
    void executerTourTyborEtSuivant();
    void afficherFinDePartie();

    Controleur controleur;
    PhaseTour phaseTour = PhaseTour::PoserCarte;
    int indexCarteSelectionnee = 0;

    QStackedWidget* pileEcrans = nullptr;
    MenuDemarrageWidget* menuAccueil = nullptr;

    // Page 1 : Configuration
    QCheckBox* chkSolo = nullptr;
    QComboBox* cmbNiveauTybor = nullptr;
    QSpinBox* spnNbJoueurs = nullptr;

    // Page 2 : Jeu
    QLabel* lblTour = nullptr;
    QLabel* lblInfosJoueurs = nullptr;
    QLabel* lblObjectifs = nullptr;
    PlateauGraphique* plateau = nullptr;
    PisteScoreGraphique* pisteScoreGraphique = nullptr;
    PiocheWidget* piocheWidget = nullptr;

    std::vector<QPushButton*> btnsMain;
    QCheckBox* chkRecto = nullptr;
    QSpinBox* spnCoordX = nullptr;
    QSpinBox* spnCoordY = nullptr;
    QPushButton* btnPoser = nullptr;
};
