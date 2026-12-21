#include "PlateauGraphique.h"
#include "Plateau.h"
#include "cartesgraphiques.h"

#include <QBrush>
#include <QApplication>
#include <QColor>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QGraphicsItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QMimeData>
#include <QMouseEvent>
#include <QPen>
#include <QString>
#include <algorithm>
#include <cmath>

PlateauGraphique::PlateauGraphique(QWidget* parent)
    : QGraphicsView(parent), scene(new QGraphicsScene(this)) {
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setAcceptDrops(true);
    viewport()->setAcceptDrops(true);
    dessinerGrille(-3, 3, -2, 2);
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    centerOn(positionCase(0, 0) + QPointF(largeurCarte / 2.0, hauteurCarte / 2.0));
}

void PlateauGraphique::dessinerGrille(int minX, int maxX, int minY, int maxY) {
    const QPen penJouable(QColor("#b7b7b7"));
    const QPen penAutre(QColor("#cbc5b6"));
    const QBrush fondJouable(QColor("#f4f1e8"));
    const QBrush fondAutre(QColor("#e1dccf"));

    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            const bool caseJouable = ((x + y) % 2 == 0);
            const QPointF pos = positionCase(x, y);

            auto* rect = scene->addRect(
                pos.x(),
                pos.y(),
                pasX,
                pasY,
                caseJouable ? penJouable : penAutre,
                caseJouable ? fondJouable : fondAutre
            );
            rect->setZValue(0);
        }
    }
}

QPointF PlateauGraphique::positionCase(int x, int y) const {
    return QPointF(origineX + x * pasX,
                   origineY - y * pasY);
}

QPoint PlateauGraphique::coordonneesCase(const QPointF& positionScene) const {
    const int colonne = static_cast<int>(std::floor((positionScene.x() - origineX) / pasX));
    const int rangee = static_cast<int>(std::floor((positionScene.y() - origineY) / pasY));
    return QPoint(colonne, -rangee);
}

void PlateauGraphique::placerCarte(QGraphicsItem* carte, int x, int y, qreal ordreAffichage) {
    if (carte == nullptr) {
        return;
    }

    scene->addItem(carte);
    carte->setPos(positionCase(x, y));
    carte->setZValue(ordreAffichage);
}

void PlateauGraphique::rafraichir(Plateau& plateau) {
    scene->clear();
    cartesAffichees.clear();

    int minX = -3;
    int maxX = 3;
    int minY = -2;
    int maxY = 2;
    std::size_t nbCartes = 0;

    qreal ordreAffichage = 1.0;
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
        placerCarte(carteGraphique, carte->getPosx(), carte->getPosy(), ordreAffichage++);
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
}

void PlateauGraphique::mousePressEvent(QMouseEvent* event) {
    if (event == nullptr) {
        return;
    }

    if (event->button() == Qt::LeftButton) {
        positionAppuiGauche = event->position().toPoint();
        appuiGaucheActif = true;
        appuiAretourneCarte = false;

        QGraphicsItem* item = itemAt(event->position().toPoint());
        if (auto* carteGraphique = dynamic_cast<CarteCoinsGraphique*>(item)) {
            if (carteGraphique->estRetournable()) {
                carteGraphique->retourner();
                appuiAretourneCarte = true;
                event->accept();
                return;
            }
        }
    }
    QGraphicsView::mousePressEvent(event);
}

void PlateauGraphique::mouseReleaseEvent(QMouseEvent* event) {
    if (event == nullptr) {
        return;
    }

    const bool appuiGauche = event->button() == Qt::LeftButton && appuiGaucheActif;
    const bool aRetourneCarte = appuiAretourneCarte;
    const QPoint positionRelachee = event->position().toPoint();
    const bool estClic = appuiGauche
        && !aRetourneCarte
        && (positionRelachee - positionAppuiGauche).manhattanLength()
            <= QApplication::startDragDistance();

    if (aRetourneCarte) {
        appuiGaucheActif = false;
        appuiAretourneCarte = false;
        event->accept();
        return;
    }

    QGraphicsView::mouseReleaseEvent(event);

    appuiGaucheActif = false;
    appuiAretourneCarte = false;

    if (estClic) {
        const QPointF positionScene = mapToScene(positionRelachee);
        if (scene->sceneRect().contains(positionScene)) {
            const QPoint caseCliquee = coordonneesCase(positionScene);
            emit caseSelectionnee(caseCliquee.x(), caseCliquee.y());
        }
    }
}

QGraphicsScene* PlateauGraphique::getScene() const {
    return scene;
}

void PlateauGraphique::dragEnterEvent(QDragEnterEvent* event) {
    if (event != nullptr && event->mimeData()->hasFormat(QString::fromLatin1(mimeTypeCarteMain))) {
        event->acceptProposedAction();
        return;
    }
    if (event != nullptr) {
        event->ignore();
    }
}

void PlateauGraphique::dragMoveEvent(QDragMoveEvent* event) {
    if (event != nullptr && event->mimeData()->hasFormat(QString::fromLatin1(mimeTypeCarteMain))) {
        event->acceptProposedAction();
        return;
    }
    if (event != nullptr) {
        event->ignore();
    }
}

void PlateauGraphique::dropEvent(QDropEvent* event) {
    if (event == nullptr
        || !event->mimeData()->hasFormat(QString::fromLatin1(mimeTypeCarteMain))) {
        if (event != nullptr) {
            event->ignore();
        }
        return;
    }

    bool indexValide = false;
    const int indexCarte = event->mimeData()
        ->data(QString::fromLatin1(mimeTypeCarteMain))
        .toInt(&indexValide);
    const QPointF positionScene = mapToScene(event->position().toPoint());
    if (!indexValide || !scene->sceneRect().contains(positionScene)) {
        event->ignore();
        return;
    }

    const QPoint caseCible = coordonneesCase(positionScene);
    emit carteDeposee(indexCarte, caseCible.x(), caseCible.y());
    event->acceptProposedAction();
}
