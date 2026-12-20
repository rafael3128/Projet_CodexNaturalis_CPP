#include "cartesgraphiques.h"
#include "cartes.h"
#include <QCursor>
#include <QPixmap>
#include <QDebug>

CarteCoinsGraphique::CarteCoinsGraphique(CarteCoins* carte, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent), cartecoins(carte)
{
    setTransformationMode(Qt::SmoothTransformation);
    majImage();
}

void CarteCoinsGraphique::setRetournable(bool autorise) {
    retournable = autorise;
    setCursor(autorise ? Qt::PointingHandCursor : Qt::ArrowCursor);
    setToolTip(autorise
        ? "Cliquez pour retourner la carte de départ (Recto / Verso)"
        : QString());
}

void CarteCoinsGraphique::retourner() {
    if(cartecoins == nullptr){
        return;
    }
    cartecoins->Retourner();
    majImage();
}

QPixmap pixmapCarteCoins(const CarteCoins* carte, bool recto, const QSize& taille) {
    if (carte == nullptr) {
        return QPixmap();
    }

    QString chemin;
    if (recto) {
        chemin = QString(":/cartes/recto/%1_recto.png").arg(carte->getId());
    } else if (carte->getType() == TypeCarte::depart) {
        chemin = QString(":/cartes/verso/%1_verso_depart.png").arg(carte->getId());
    } else {
        QString type;
        switch (carte->getType()) {
        case TypeCarte::ressource: type = "ressource"; break;
        case TypeCarte::dorure:    type = "dorure";    break;
        default: break;
        }

        QString couleur;
        switch (carte->getCouleur()) {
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
        return QPixmap();
    }
    return pix.scaled(taille, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

void CarteCoinsGraphique::majImage() {
    if (cartecoins == nullptr) {
        return;
    }
    QPixmap pix = pixmapCarteCoins(cartecoins, cartecoins->getRecto());
    if (!pix.isNull()) {
        setPixmap(pix);
    }
}

CarteObjectifGraphique::CarteObjectifGraphique(CarteObjectif* carte, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent), carteobjectif(carte) {
    majImage();
}

void CarteObjectifGraphique::majImage() {
    if(carteobjectif == nullptr){
        return;
    }
    const QString chemin = QString(":/cartes/recto/%1_recto.png").arg(carteobjectif->getId());

    QPixmap pix(chemin);
    if (pix.isNull()) {
        qDebug() << "Image introuvable :" << chemin;
        return;
    }
    setPixmap(pix.scaled(85, 60, Qt::KeepAspectRatio, Qt::SmoothTransformation));
}
