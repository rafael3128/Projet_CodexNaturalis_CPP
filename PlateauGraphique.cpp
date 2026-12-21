#include "PlateauGraphique.h"
#include "Plateau.h"
#include "cartesgraphiques.h"

#include <QApplication>
#include <QBrush>
#include <QColor>
#include <QCursor>
#include <QDragEnterEvent>
#include <QDragLeaveEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QEvent>
#include <QFont>
#include <QGraphicsItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QMimeData>
#include <QMouseEvent>
#include <QPen>
#include <QRectF>
#include <QString>
#include <algorithm>
#include <limits>
#include <set>

namespace {
    QPen styleBordureEmplacementNormal() {
        return QPen(QColor("#2e7d32"), 2, Qt::DashLine);
    }

    QBrush styleFondEmplacementNormal() {
        return QBrush(QColor(76, 175, 80, 34));
    }

    QPen styleBordureEmplacementSurvole() {
        return QPen(QColor("#1b5e20"), 3, Qt::SolidLine);
    }

    QBrush styleFondEmplacementSurvole() {
        return QBrush(QColor(76, 175, 80, 78));
    }
}

PlateauGraphique::PlateauGraphique(QWidget* parent)
    : QGraphicsView(parent), scene(new QGraphicsScene(this)) {
    setScene(scene);
    setRenderHint(QPainter::Antialiasing);
    setBackgroundBrush(QBrush(QColor("#f4f1e8")));
    setDragMode(QGraphicsView::ScrollHandDrag);
    setMouseTracking(true);
    viewport()->setMouseTracking(true);
    setAcceptDrops(true);
    viewport()->setAcceptDrops(true);
    dessinerGrille(-3, 3, -2, 2);
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    centerOn(positionCase(0, 0) + QPointF(largeurCarte / 2.0, hauteurCarte / 2.0));
}

void PlateauGraphique::dessinerGrille(int minX, int maxX, int minY, int maxY) {
    // Grille discrète centrée exactement sur le centre des cartes
    const QPen penGrille(QColor("#e3ddd0"), 1, Qt::DotLine);
    const QBrush fondGrille(QColor("#f4f1e8"));

    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            const QPointF pos = positionCase(x, y);
            auto* rect = scene->addRect(
                pos.x() + recouvrementLargeur / 2.0,
                pos.y() + recouvrementHauteur / 2.0,
                pasX,
                pasY,
                penGrille,
                fondGrille
            );
            rect->setZValue(0);
        }
    }
}

void PlateauGraphique::dessinerEmplacementsValides() {
    emplacementsValides.clear();
    emplacementSurvole = nullptr;

    if (plateauCourant == nullptr || !autoriserInteractions) {
        return;
    }

    std::set<std::pair<int, int>> candidats;
    bool plateauVide = true;

    for (CarteCoins* carte : *plateauCourant) {
        if (carte == nullptr) {
            continue;
        }
        plateauVide = false;
        const int cx = carte->getPosx();
        const int cy = carte->getPosy();
        candidats.insert({ cx - 1, cy + 1 });
        candidats.insert({ cx + 1, cy + 1 });
        candidats.insert({ cx - 1, cy - 1 });
        candidats.insert({ cx + 1, cy - 1 });
    }

    if (plateauVide) {
        candidats.insert({ 0, 0 });
    }

    QFont policePlus;
    policePlus.setPointSize(18);
    policePlus.setBold(true);

    for (const auto& coord : candidats) {
        const int x = coord.first;
        const int y = coord.second;
        if (!plateauCourant->peutPoserA(x, y)) {
            continue;
        }

        const QPointF pos = positionCase(x, y);
        auto* rect = scene->addRect(
            pos.x(),
            pos.y(),
            largeurCarte,
            hauteurCarte,
            styleBordureEmplacementNormal(),
            styleFondEmplacementNormal()
        );
        const QString infoBulle = QString("Poser la carte en (%1, %2)").arg(x).arg(y);
        rect->setZValue(0.5);
        rect->setToolTip(infoBulle);

        auto* etiquette = scene->addSimpleText("+", policePlus);
        etiquette->setBrush(QBrush(QColor("#2e7d32")));
        etiquette->setZValue(0.6);
        etiquette->setAcceptedMouseButtons(Qt::NoButton);
        etiquette->setToolTip(infoBulle);
        const QRectF bounds = etiquette->boundingRect();
        etiquette->setPos(
            pos.x() + (largeurCarte - bounds.width()) / 2.0,
            pos.y() + (hauteurCarte - bounds.height()) / 2.0
        );

        emplacementsValides.push_back({ QPoint(x, y), rect });
    }
}

QPointF PlateauGraphique::positionCase(int x, int y) const {
    return QPointF(origineX + x * pasX,
                   origineY - y * pasY);
}

bool PlateauGraphique::trouverEmplacementValide(
    const QPointF& positionScene,
    QPoint& resultat,
    QGraphicsRectItem** itemTrouve
) const {
    bool trouve = false;
    qreal meilleureDistCarree = std::numeric_limits<qreal>::max();
    QPoint meilleureCoord;
    QGraphicsRectItem* meilleurItem = nullptr;

    for (const auto& entry : emplacementsValides) {
        QGraphicsRectItem* rectItem = entry.second;
        if (rectItem == nullptr) {
            continue;
        }
        const QRectF zone = rectItem->rect();
        if (!zone.contains(positionScene)) {
            continue;
        }

        const QPointF delta = positionScene - zone.center();
        const qreal distCarree = delta.x() * delta.x() + delta.y() * delta.y();
        if (distCarree < meilleureDistCarree) {
            meilleureDistCarree = distCarree;
            meilleureCoord = entry.first;
            meilleurItem = rectItem;
            trouve = true;
        }
    }

    if (trouve) {
        resultat = meilleureCoord;
        if (itemTrouve != nullptr) {
            *itemTrouve = meilleurItem;
        }
    }
    return trouve;
}

void PlateauGraphique::reinitialiserSurvolEmplacement() {
    if (emplacementSurvole != nullptr) {
        emplacementSurvole->setPen(styleBordureEmplacementNormal());
        emplacementSurvole->setBrush(styleFondEmplacementNormal());
        emplacementSurvole = nullptr;
    }
}

void PlateauGraphique::mettreAJourSurvolEmplacement(const QPointF& positionScene, bool ignorerCartesPlacees) {
    QGraphicsRectItem* cible = nullptr;
    if (autoriserInteractions) {
        bool surCartePlacee = false;
        if (ignorerCartesPlacees) {
            QGraphicsItem* itemDessus = scene->itemAt(positionScene, transform());
            surCartePlacee = (dynamic_cast<CarteCoinsGraphique*>(itemDessus) != nullptr);
        }

        if (!surCartePlacee) {
            QPoint coord;
            trouverEmplacementValide(positionScene, coord, &cible);
        }
    }

    if (cible == emplacementSurvole) {
        return;
    }

    reinitialiserSurvolEmplacement();
    if (cible != nullptr) {
        cible->setPen(styleBordureEmplacementSurvole());
        cible->setBrush(styleFondEmplacementSurvole());
        emplacementSurvole = cible;
    }
}

void PlateauGraphique::placerCarte(QGraphicsItem* carte, int x, int y, qreal ordreAffichage) {
    if (carte == nullptr) {
        return;
    }

    scene->addItem(carte);
    carte->setPos(positionCase(x, y));
    carte->setZValue(ordreAffichage);
}

void PlateauGraphique::rafraichir(Plateau& plateau, bool interactionActive) {
    plateauCourant = &plateau;
    autoriserInteractions = interactionActive;

    scene->clear();
    cartesAffichees.clear();
    emplacementsValides.clear();
    emplacementSurvole = nullptr;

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
    dessinerEmplacementsValides();

    for (CarteCoins* carte : plateau) {
        if (carte == nullptr) {
            continue;
        }

        auto* carteGraphique = new CarteCoinsGraphique(carte);
        if (autoriserInteractions && nbCartes == 1 && carte->getType() == TypeCarte::depart) {
            carteGraphique->setRetournable(true);
        }
        cartesAffichees.push_back(carteGraphique);
        placerCarte(carteGraphique, carte->getPosx(), carte->getPosy(), ordreAffichage++);
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-40, -40, 40, 40));
}

void PlateauGraphique::reinitialiser() {
    plateauCourant = nullptr;
    autoriserInteractions = false;
    scene->clear();
    cartesAffichees.clear();
    emplacementsValides.clear();
    emplacementSurvole = nullptr;
    appuiGaucheActif = false;
    appuiAretourneCarte = false;
    dessinerGrille(-3, 3, -2, 2);
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    viewport()->setCursor(Qt::OpenHandCursor);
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
                if (plateauCourant != nullptr) {
                    rafraichir(*plateauCourant, autoriserInteractions);
                }
                appuiAretourneCarte = true;
                event->accept();
                return;
            }
        }
    }
    QGraphicsView::mousePressEvent(event);
}

void PlateauGraphique::mouseMoveEvent(QMouseEvent* event) {
    QGraphicsView::mouseMoveEvent(event);
    if (event != nullptr && !appuiGaucheActif) {
        const QPoint posVue = event->position().toPoint();
        mettreAJourSurvolEmplacement(mapToScene(posVue), true);

        bool surCarteRetournable = false;
        if (autoriserInteractions) {
            if (auto* carteGraphique = dynamic_cast<CarteCoinsGraphique*>(itemAt(posVue))) {
                surCarteRetournable = carteGraphique->estRetournable();
            }
        }

        viewport()->setCursor(
            (emplacementSurvole != nullptr || surCarteRetournable)
                ? Qt::PointingHandCursor
                : Qt::OpenHandCursor
        );
    }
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

    if (estClic && autoriserInteractions) {
        QGraphicsItem* itemDessus = itemAt(positionRelachee);
        if (dynamic_cast<CarteCoinsGraphique*>(itemDessus) != nullptr) {
            return;
        }

        const QPointF positionScene = mapToScene(positionRelachee);
        QPoint caseCliquee;
        if (trouverEmplacementValide(positionScene, caseCliquee)) {
            emit caseSelectionnee(caseCliquee.x(), caseCliquee.y());
        }
    }
}

void PlateauGraphique::leaveEvent(QEvent* event) {
    reinitialiserSurvolEmplacement();
    viewport()->setCursor(Qt::OpenHandCursor);
    QGraphicsView::leaveEvent(event);
}

QGraphicsScene* PlateauGraphique::getScene() const {
    return scene;
}

void PlateauGraphique::dragEnterEvent(QDragEnterEvent* event) {
    if (event != nullptr
        && autoriserInteractions
        && event->mimeData()->hasFormat(QString::fromLatin1(mimeTypeCarteMain))) {
        event->acceptProposedAction();
        return;
    }
    if (event != nullptr) {
        event->ignore();
    }
}

void PlateauGraphique::dragMoveEvent(QDragMoveEvent* event) {
    if (event != nullptr
        && autoriserInteractions
        && event->mimeData()->hasFormat(QString::fromLatin1(mimeTypeCarteMain))) {
        mettreAJourSurvolEmplacement(mapToScene(event->position().toPoint()), false);
        if (emplacementSurvole != nullptr) {
            event->acceptProposedAction();
        } else {
            event->ignore();
        }
        return;
    }
    if (event != nullptr) {
        event->ignore();
    }
}

void PlateauGraphique::dragLeaveEvent(QDragLeaveEvent* event) {
    reinitialiserSurvolEmplacement();
    QGraphicsView::dragLeaveEvent(event);
}

void PlateauGraphique::dropEvent(QDropEvent* event) {
    reinitialiserSurvolEmplacement();

    if (event == nullptr
        || !autoriserInteractions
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
    QPoint caseCible;
    if (!indexValide || !trouverEmplacementValide(positionScene, caseCible)) {
        event->ignore();
        return;
    }

    emit carteDeposee(indexCarte, caseCible.x(), caseCible.y());
    event->acceptProposedAction();
}
