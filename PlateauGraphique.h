#pragma once

#include <QGraphicsView>
#include <vector>

class QGraphicsItem;
class QGraphicsScene;
class QMouseEvent;
class CarteCoinsGraphique;
class Plateau;

class PlateauGraphique : public QGraphicsView {
    Q_OBJECT

public:
    explicit PlateauGraphique(QWidget* parent = nullptr);

    void rafraichir(Plateau& plateau);
    void placerCarte(QGraphicsItem* carte, int x, int y);
    QPointF positionCase(int x, int y) const;

    QGraphicsScene* getScene() const;

protected:
    void mousePressEvent(QMouseEvent* event) override;

private:
    static constexpr int largeurCarte = 170;
    static constexpr int hauteurCarte = 120;

    QGraphicsScene* scene;
    std::vector<CarteCoinsGraphique*> cartesAffichees;

    void dessinerGrille(int minX, int maxX, int minY, int maxY);
};
