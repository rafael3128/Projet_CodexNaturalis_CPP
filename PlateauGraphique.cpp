#include "PlateauGraphique.h"
#include "Plateau.h"
#include "cartesgraphiques.h"

#include <QGraphicsItem>
#include <QGraphicsScene>
#include <QPen>
#include <QBrush>

PlateauGraphique::PlateauGraphique(QWidget* parent)
    : QGraphicsView(parent), scene(new QGraphicsScene(this)) {
    scene->setSceneRect(0, 0, 960, 650);
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::NoDrag);
    dessinerGrille();
}

void PlateauGraphique::dessinerGrille() {
    const QPen pen(QColor("#b7b7b7"));

    for (int y = -2; y <= 2; ++y) {
        for (int x = -3; x <= 3; ++x) {
            scene->addRect(positionCase(x, y).x(),
                           positionCase(x, y).y(),
                           largeurCarte,
                           hauteurCarte,
                           pen,
                           QBrush(QColor("#f4f1e8")));
        }
    }
}

QPointF PlateauGraphique::positionCase(int x, int y) const {
    const qreal origineX = 360.0;
    const qreal origineY = 240.0;

    return QPointF(origineX + x * largeurCarte,
                   origineY - y * hauteurCarte);
}

void PlateauGraphique::placerCarte(QGraphicsItem* carte, int x, int y) {
    if (carte == nullptr) {
        return;
    }

    scene->addItem(carte);
    carte->setPos(positionCase(x, y));
    carte->setZValue(1);
}

void PlateauGraphique::rafraichir(Plateau& plateau) {
    for (CarteCoinsGraphique* carte : cartesAffichees) {
        scene->removeItem(carte);
        delete carte;
    }
    cartesAffichees.clear();

    for (CarteCoins* carte : plateau) {
        if (carte == nullptr) {
            continue;
        }

        auto* carteGraphique = new CarteCoinsGraphique(carte);
        cartesAffichees.push_back(carteGraphique);
        placerCarte(carteGraphique, carte->getPosx(), carte->getPosy());
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
}

QGraphicsScene* PlateauGraphique::getScene() const {
    return scene;
}
