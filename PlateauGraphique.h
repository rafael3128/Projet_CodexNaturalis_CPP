#pragma once

#include <QGraphicsView>
#include <QPoint>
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
    void placerCarte(QGraphicsItem* carte, int x, int y, qreal ordreAffichage = 1.0);
    QPointF positionCase(int x, int y) const;

    QGraphicsScene* getScene() const;

signals:
    void caseSelectionnee(int x, int y);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    static constexpr int largeurCarte = 170;
    static constexpr int hauteurCarte = 120;
    static constexpr qreal origineX = 360.0;
    static constexpr qreal origineY = 240.0;
    static constexpr qreal pasX = largeurCarte / 2.0;
    static constexpr qreal pasY = hauteurCarte / 2.0;

    QGraphicsScene* scene;
    std::vector<CarteCoinsGraphique*> cartesAffichees;
    QPoint positionAppuiGauche;
    bool appuiGaucheActif = false;
    bool appuiAretourneCarte = false;

    void dessinerGrille(int minX, int maxX, int minY, int maxY);
    QPoint coordonneesCase(const QPointF& positionScene) const;
};
