#pragma once

#include <QGraphicsView>
#include <QPoint>
#include <utility>
#include <vector>

class QEvent;
class QGraphicsItem;
class QGraphicsRectItem;
class QGraphicsScene;
class QDragEnterEvent;
class QDragLeaveEvent;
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

    void rafraichir(Plateau& plateau, bool interactionActive = true);
    void reinitialiser();
    void placerCarte(QGraphicsItem* carte, int x, int y, qreal ordreAffichage = 1.0);
    QPointF positionCase(int x, int y) const;

    QGraphicsScene* getScene() const;

signals:
    void caseSelectionnee(int x, int y);
    void carteDeposee(int indexCarte, int x, int y);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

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
    Plateau* plateauCourant = nullptr;
    bool autoriserInteractions = true;
    std::vector<CarteCoinsGraphique*> cartesAffichees;
    std::vector<std::pair<QPoint, QGraphicsRectItem*>> emplacementsValides;
    QGraphicsRectItem* emplacementSurvole = nullptr;
    QPoint positionAppuiGauche;
    bool appuiGaucheActif = false;
    bool appuiAretourneCarte = false;

    void dessinerGrille(int minX, int maxX, int minY, int maxY);
    void dessinerEmplacementsValides();
    bool trouverEmplacementValide(const QPointF& positionScene, QPoint& resultat, QGraphicsRectItem** itemTrouve = nullptr) const;
    void mettreAJourSurvolEmplacement(const QPointF& positionScene, bool ignorerCartesPlacees);
    void reinitialiserSurvolEmplacement();
};
