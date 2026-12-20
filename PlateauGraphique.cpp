#include "PlateauGraphique.h"
#include "Plateau.h"
#include "cartesgraphiques.h"

#include <QBrush>
#include <QColor>
#include <QFont>
#include <QGraphicsItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QMouseEvent>
#include <QPen>
#include <algorithm>

PlateauGraphique::PlateauGraphique(QWidget* parent)
    : QGraphicsView(parent), scene(new QGraphicsScene(this)) {
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::ScrollHandDrag);
    dessinerGrille(-3, 3, -2, 2);
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    centerOn(positionCase(0, 0) + QPointF(largeurCarte / 2.0, hauteurCarte / 2.0));
}

void PlateauGraphique::dessinerGrille(int minX, int maxX, int minY, int maxY) {
    const QPen penJouable(QColor("#b7b7b7"));
    const QPen penAutre(QColor("#cbc5b6"));
    const QBrush fondJouable(QColor("#f4f1e8"));
    const QBrush fondAutre(QColor("#e1dccf"));

    QFont policeCoord;
    policeCoord.setPointSize(11);
    policeCoord.setBold(true);

    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            const bool caseJouable = ((x + y) % 2 == 0);
            const QPointF pos = positionCase(x, y);

            auto* rect = scene->addRect(
                pos.x(),
                pos.y(),
                largeurCarte,
                hauteurCarte,
                caseJouable ? penJouable : penAutre,
                caseJouable ? fondJouable : fondAutre
            );
            rect->setZValue(0);

            auto* etiquette = scene->addSimpleText(QString("(%1, %2)").arg(x).arg(y), policeCoord);
            etiquette->setBrush(QBrush(caseJouable ? QColor("#555555") : QColor("#9e998e")));
            etiquette->setZValue(0.5);

            const QRectF bounds = etiquette->boundingRect();
            etiquette->setPos(
                pos.x() + (largeurCarte - bounds.width()) / 2.0,
                pos.y() + (hauteurCarte - bounds.height()) / 2.0
            );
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
    scene->clear();
    cartesAffichees.clear();

    int minX = -3;
    int maxX = 3;
    int minY = -2;
    int maxY = 2;
    std::size_t nbCartes = 0;

    for (CarteCoins* carte : plateau) {
        if (carte == nullptr) {
            continue;
        }
        ++nbCartes;
        minX = std::min(minX, carte->getPosx() - 2);
        maxX = std::max(maxX, carte->getPosx() + 2);
        minY = std::min(minY, carte->getPosy() - 2);
        maxY = std::max(maxY, carte->getPosy() + 2);
    }

    dessinerGrille(minX, maxX, minY, maxY);

    for (CarteCoins* carte : plateau) {
        if (carte == nullptr) {
            continue;
        }

        auto* carteGraphique = new CarteCoinsGraphique(carte);
        if (nbCartes == 1 && carte->getType() == TypeCarte::depart) {
            carteGraphique->setRetournable(true);
        }
        cartesAffichees.push_back(carteGraphique);
        placerCarte(carteGraphique, carte->getPosx(), carte->getPosy());
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
}

void PlateauGraphique::mousePressEvent(QMouseEvent* event) {
    if (event != nullptr && event->button() == Qt::LeftButton) {
        QGraphicsItem* item = itemAt(event->position().toPoint());
        if (auto* carteGraphique = dynamic_cast<CarteCoinsGraphique*>(item)) {
            if (carteGraphique->estRetournable()) {
                carteGraphique->retourner();
                event->accept();
                return;
            }
        }
    }
    QGraphicsView::mousePressEvent(event);
}

QGraphicsScene* PlateauGraphique::getScene() const {
    return scene;
}
