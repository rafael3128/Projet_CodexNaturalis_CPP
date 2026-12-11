#include "FenetrePrincipale.h"

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

FenetrePrincipale::FenetrePrincipale(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Codex Naturalis");
    resize(900, 600);

    auto* scene = new QGraphicsScene(this);
    scene->setSceneRect(0, 0, 850, 550);

    auto* view = new QGraphicsView(scene, this);
    view->setRenderHint(QPainter::Antialiasing);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* titre = new QLabel("Plateau Codex Naturalis", central);
    titre->setAlignment(Qt::AlignCenter);
    layout->addWidget(titre);
    layout->addWidget(view);

    setCentralWidget(central);
}
