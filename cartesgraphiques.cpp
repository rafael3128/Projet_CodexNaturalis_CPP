#include "cartesgraphiques.h"
#include "cartes.h"
#include <QPixmap>
#include <QDebug>

CarteCoinsGraphique::CarteCoinsGraphique(CarteCoins* carte, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent), cartecoins(carte)
{
    setTransformationMode(Qt::SmoothTransformation);
    majImage();
}

void CarteCoinsGraphique::retourner() {
    if(cartecoins == nullptr){
        return;
    }
    cartecoins->Retourner();
    majImage();
}

void CarteCoinsGraphique::majImage() {
    QString chemin;
     if(cartecoins == nullptr){
        return;
    }
    if (cartecoins->getRecto()) {
        chemin = QString(":/cartes/recto/%1_recto.png").arg(cartecoins->getId());
    } else if (cartecoins->getType() == TypeCarte::depart) {
        chemin = QString(":/cartes/verso/%1_verso_depart.png").arg(cartecoins->getId());
    } else {
        QString type;
        switch (cartecoins->getType()) {
        case TypeCarte::ressource: type = "ressource"; break;
        case TypeCarte::dorure:    type = "dorure";    break;
        default: break;
        }

        QString couleur;
        switch (cartecoins->getCouleur()) {
        case Couleur::rouge:  couleur = "rouge";  break;
        case Couleur::vert:   couleur = "vert";   break;
        case Couleur::bleu:   couleur = "bleu";   break;
        case Couleur::violet: couleur = "violet"; break;
        default: break;
        }


        chemin = QString(":/cartes/verso/%1_%2_verso.png").arg(type, couleur);
    }

    QPixmap pix(chemin);
    if (pix.isNull()) {
        qDebug() << "Image introuvable :" << chemin;
        return;
    }
    setPixmap(pix.scaled(170, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}

CarteObjectifGraphique::CarteObjectifGraphique(CarteObjectif* carte, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent), carteobjectif(carte) {
    majImage();
}

void CarteObjectifGraphique::majImage() {
    if(carteobjectif == nullptr){
        return;
    }
    const QString chemin = QString(":/cartes/recto/%1.recto.png").arg(carteobjectif->getId());

    QPixmap pix(chemin);
    if (pix.isNull()) {
        qDebug() << "Image introuvable :" << chemin;
        return;
    }
    setPixmap(pix.scaled(170, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
