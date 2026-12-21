#pragma once

#include <QMainWindow>
#include <QPoint>
#include <array>
#include <string>
#include <utility>
#include <vector>
#include "Controleur.h"

class QStackedWidget;
class QEvent;
class QLabel;
class QLineEdit;
class QPushButton;
class QComboBox;
class QSpinBox;
class QCheckBox;
class QWidget;
class MenuDemarrageWidget;
class PlateauGraphique;
class PiocheWidget;
class PisteScoreGraphique;
class RessourcesTyborWidget;

class FenetrePrincipale : public QMainWindow {
    Q_OBJECT

public:
    explicit FenetrePrincipale(QWidget* parent = nullptr);
   
protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void onPlateauJoueurChange(int index);
    void revenirSurMonPlateau();

    void ouvrirConfigurationPartie();
    void commencerSaisieJoueurs();
    void validerJoueurCourant();
    void retourSaisieJoueur();
    void lancerPartieDepuisConfig();
    void choisirObjectifSecret(int choix);
    void afficherMenuAccueil();
    void afficherVueJeu();

    void onCartePiochee(int choixPioche);

private:
     bool suivreJoueurCourant = true;
    unsigned int indexPlateauAffiche = 0;
    QComboBox* cmbPlateauJoueur = nullptr;
    QPushButton* btnMonPlateau = nullptr;

    enum class PhaseTour {
        PoserCarte,
        PiocherCarte,
        Terminee
    };

    void preparerEcranSaisieJoueur();
    void preparerEcranChoixObjectif();
    void rafraichirInterface();
    void executerTourTyborEtSuivant();
    void afficherFinDePartie();
    void poserCarteSelectionnee(int x, int y);
    void selectionnerCarteMain(int index);

    Controleur controleur;
    PhaseTour phaseTour = PhaseTour::PoserCarte;
    int indexCarteSelectionnee = 0;
    int indexCarteEnCoursGlissement = -1;
    QPoint positionAppuiCarte;

    // État temporaire de la configuration en cours
    bool configSolo = true;
    NiveauTybor configNiveau = NiveauTybor::Normal;
    int configNbJoueurs = 1;
    std::vector<std::pair<std::string, CouleurPion>> specsEnCours;
    std::vector<CouleurPion> couleursRestantes;
    unsigned int indexJoueurChoixObjectif = 0;
    std::array<CarteObjectif*, 2> objectifsSecretsProposes = { nullptr, nullptr };

    QStackedWidget* pileEcrans = nullptr;
    MenuDemarrageWidget* menuAccueil = nullptr;
    QWidget* pageConfig = nullptr;
    QWidget* pageSaisieJoueur = nullptr;
    QWidget* pageChoixObjectif = nullptr;
    QWidget* pageJeu = nullptr;

    // Page 1 : Configuration mode & nombre de joueurs
    QCheckBox* chkSolo = nullptr;
    QComboBox* cmbNiveauTybor = nullptr;
    QSpinBox* spnNbJoueurs = nullptr;

    // Page 2 : Saisie début (nom + couleur restante pour chaque joueur)
    QLabel* lblTitreSaisieJoueur = nullptr;
    QLineEdit* editNomJoueur = nullptr;
    QComboBox* cmbCouleurJoueur = nullptr;
    QPushButton* btnValiderJoueur = nullptr;

    // Page 3 : Choix de l'objectif secret (tour par tour)
    QLabel* lblTitreChoixObjectif = nullptr;
    std::array<QLabel*, 2> lblObjectifsCommunsImg = { nullptr, nullptr };
    std::array<QPushButton*, 2> btnsObjectifSecret = { nullptr, nullptr };

    // Page 4 : Jeu
    QLabel* lblTour = nullptr;
    QLabel* lblInfosJoueurs = nullptr;
    std::array<QLabel*, 2> lblObjectifsCommunsJeu = { nullptr, nullptr };
    QLabel* lblObjectifSecretJeu = nullptr;
    PlateauGraphique* plateau = nullptr;
    PisteScoreGraphique* pisteScoreGraphique = nullptr;
    RessourcesTyborWidget* ressourcesTyborWidget = nullptr;
    PiocheWidget* piocheWidget = nullptr;

    std::vector<QPushButton*> btnsMain;
    QCheckBox* chkRecto = nullptr;
};
