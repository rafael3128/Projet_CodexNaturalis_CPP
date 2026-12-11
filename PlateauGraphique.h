#pragma once

#include <QGraphicsView>

class QGraphicsItem;
class QGraphicsScene;

class PlateauGraphique : public QGraphicsView {
    Q_OBJECT

public:
    explicit PlateauGraphique(QWidget* parent = nullptr);

    void placerCarte(QGraphicsItem* carte, int x, int y);
    QPointF positionCase(int x, int y) const;

    QGraphicsScene* getScene() const;

private:
    static constexpr int largeurCarte = 170;
    static constexpr int hauteurCarte = 120;

    QGraphicsScene* scene;

    void dessinerGrille();
};
