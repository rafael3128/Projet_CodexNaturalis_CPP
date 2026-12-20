#pragma once
#include <QGraphicsPixmapItem>

#include <QPixmap>
#include <QSize>

class CarteCoins;
class CarteObjectif;

// Construit l'image d'une carte pour la face demandée (sans modifier la carte)
QPixmap pixmapCarteCoins(const CarteCoins* carte, bool recto, const QSize& taille = QSize(170, 120));


class CarteCoinsGraphique : public QGraphicsPixmapItem {
public:
    explicit CarteCoinsGraphique(CarteCoins* carte, QGraphicsItem* parent = nullptr);

    CarteCoins* getCarteCoins() const { return cartecoins; }
    bool estRetournable() const { return retournable; }
    void setRetournable(bool autorise);
    void retourner();

private:
    CarteCoins* cartecoins;
    bool retournable = false;
    void majImage();
};

class CarteObjectifGraphique : public QGraphicsPixmapItem {
public:
    explicit CarteObjectifGraphique(CarteObjectif* carte, QGraphicsItem* parent = nullptr);

    CarteObjectif* getCarteObjectif() const { return carteobjectif; }

private:
    CarteObjectif* carteobjectif;
    void majImage();
};