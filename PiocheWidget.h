
#pragma once 

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <array>

class Jeu;

class PiocheWidget : public QWidget {
    Q_OBJECT

public:
    explicit PiocheWidget(QWidget* parent = nullptr);
    void rafraichir(const Jeu* jeu, bool actif);

signals:
    void cartePiochee(int choixPioche); // 1..2: ressource visible, 3: pioche ressource, 4..5: dorure visible, 6: pioche dorure

private:
    std::array<QPushButton*, 2> btnsRessourceVisible;
    QPushButton* btnPiocheRessource;
    QLabel* lblNbPiocheRessource;
    std::array<QPushButton*, 2> btnsDorureVisible;
    QPushButton* btnPiocheDorure;
    QLabel* lblNbPiocheDorure;
    QLabel* lblEtat;
};
