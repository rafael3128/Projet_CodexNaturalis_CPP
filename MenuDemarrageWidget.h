#pragma once

#include <QWidget>
#include <QPushButton>

class MenuDemarrageWidget : public QWidget {
    Q_OBJECT

public:
    explicit MenuDemarrageWidget(QWidget* parent = nullptr);

    void setPartieEnCoursDisponible(bool disponible);

signals:
    void nouvellePartieDemandee();
    void reprendrePartieDemandee();
    void quitterApplicationDemande();

private:
    QPushButton* btnNouvellePartie;
    QPushButton* btnReprendre;
    QPushButton* btnQuitter;
};