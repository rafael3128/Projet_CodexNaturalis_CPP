#pragma once

#include <QMainWindow>

class QStackedWidget;
class MenuDemarrageWidget;
class PlateauGraphique;
class PiocheWidget;
class PisteScoreGraphique;

class FenetrePrincipale : public QMainWindow {
    Q_OBJECT

public:
    explicit FenetrePrincipale(QWidget* parent = nullptr);

private slots:
    void afficherMenuAccueil();
    void afficherVueJeu();
    void demarrerNouvellePartiePlaceholder();

private:
    QStackedWidget* pileEcrans = nullptr;
    MenuDemarrageWidget* menuAccueil = nullptr;
    PlateauGraphique* plateau = nullptr;
    PiocheWidget* piocheWidget = nullptr;
    PisteScoreGraphique* pisteScoreGraphique = nullptr;
};
