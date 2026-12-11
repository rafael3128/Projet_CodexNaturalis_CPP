#include "FenetrePrincipale.h"

#include "PlateauGraphique.h"

#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

FenetrePrincipale::FenetrePrincipale(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Codex Naturalis");
    resize(1000, 700);

    auto* plateau = new PlateauGraphique(this);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* titre = new QLabel("Plateau Codex Naturalis", central);
    titre->setAlignment(Qt::AlignCenter);
    layout->addWidget(titre);
    layout->addWidget(plateau);

    setCentralWidget(central);
}
