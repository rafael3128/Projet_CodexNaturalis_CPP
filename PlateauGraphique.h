#pragma once

#include <QGraphicsView>
#include <QPoint>
#include <vector>

class QGraphicsItem;
class QGraphicsScene;
class QDragEnterEvent;
class QDragMoveEvent;
class QMouseEvent;
class QDropEvent;
class CarteCoinsGraphique;
class Plateau;

class PlateauGraphique : public QGraphicsView {
    Q_OBJECT

public:
    static constexpr const char* mimeTypeCarteMain = "application/x-lo21-codexnaturalis-carte-main";

    explicit PlateauGraphique(QWidget* parent = nullptr);

    void rafraichir(Plateau& plateau);
    void placerCarte(QGraphicsItem* carte, int x, int y, qreal ordreAffichage = 1.0);
    QPointF positionCase(int x, int y) const;

    QGraphicsScene* getScene() const;

signals:
    void caseSelectionnee(int x, int y);
    void carteDeposee(int indexCarte, int x, int y);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    static constexpr qreal largeurCarte = 170.0;
    static constexpr qreal hauteurCarte = 113.0;
    static constexpr qreal origineX = 360.0;
    static constexpr qreal origineY = 240.0;
    static constexpr qreal recouvrementLargeur = largeurCarte * 0.25;
    static constexpr qreal recouvrementHauteur = hauteurCarte * 0.44;
    static constexpr qreal pasX = largeurCarte - recouvrementLargeur;
    static constexpr qreal pasY = hauteurCarte - recouvrementHauteur;

    QGraphicsScene* scene;
    std::vector<CarteCoinsGraphique*> cartesAffichees;
    QPoint positionAppuiGauche;
    bool appuiGaucheActif = false;
    bool appuiAretourneCarte = false;

    void dessinerGrille(int minX, int maxX, int minY, int maxY);
    QPoint coordonneesCase(const QPointF& positionScene) const;
};
