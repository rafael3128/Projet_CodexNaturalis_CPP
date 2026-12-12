#pragma once
#include <QGraphicsPixmapItem>

class CarteCoins;
class CarteObjectif;

class CarteCoinsGraphique : public QGraphicsPixmapItem {
public:
    explicit CarteCoinsGraphique(CarteCoins* carte, QGraphicsItem* parent = nullptr);

    CarteCoins* getCarteCoins() const { return cartecoins; }
    void retourner();

private:
    CarteCoins* cartecoins;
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