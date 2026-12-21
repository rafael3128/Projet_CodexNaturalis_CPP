#include "RessourcesTyborWidget.h"

#include "Tybor.h"

#include <QColor>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QString>
#include <QVBoxLayout>

#include <cstddef>

namespace {

class RessourceIcone : public QWidget {
public:
    explicit RessourceIcone(Ressource ressource, QWidget* parent = nullptr)
        : QWidget(parent), ressource(ressource) {
        setFixedSize(32, 32);
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        switch (ressource) {
        case Ressource::insecte:
            dessinerInsecte(painter);
            break;
        case Ressource::animal:
            dessinerEmpreinte(painter);
            break;
        case Ressource::plante:
            dessinerPlante(painter);
            break;
        case Ressource::champignon:
            dessinerChampignon(painter);
            break;
        }
    }

private:
    Ressource ressource;

    static void dessinerInsecte(QPainter& painter) {
        const QColor corps("#6a4c93");
        painter.setPen(QPen(corps, 2, Qt::SolidLine, Qt::RoundCap));
        painter.setBrush(QColor("#cdb4db"));
        painter.drawEllipse(QRectF(6, 10, 9, 7));
        painter.drawEllipse(QRectF(17, 10, 9, 7));
        painter.setBrush(corps);
        painter.drawEllipse(QRectF(13, 14, 7, 11));
        painter.drawEllipse(QRectF(14, 7, 5, 5));
        painter.drawLine(QPointF(14, 8), QPointF(10, 4));
        painter.drawLine(QPointF(18, 8), QPointF(22, 4));
        painter.drawLine(QPointF(13, 18), QPointF(8, 23));
        painter.drawLine(QPointF(20, 18), QPointF(25, 23));
    }

    static void dessinerEmpreinte(QPainter& painter) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#4c78a8"));
        painter.drawEllipse(QRectF(5, 5, 7, 8));
        painter.drawEllipse(QRectF(13, 2, 7, 8));
        painter.drawEllipse(QRectF(21, 6, 7, 8));
        painter.drawEllipse(QRectF(8, 17, 17, 12));
    }

    static void dessinerPlante(QPainter& painter) {
        painter.setPen(QPen(QColor("#438a50"), 3, Qt::SolidLine, Qt::RoundCap));
        painter.drawLine(QPointF(16, 28), QPointF(16, 7));

        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#77b77d"));
        QPainterPath feuilleGauche;
        feuilleGauche.moveTo(15, 19);
        feuilleGauche.cubicTo(5, 19, 5, 11, 6, 9);
        feuilleGauche.cubicTo(13, 10, 16, 14, 15, 19);
        painter.drawPath(feuilleGauche);

        QPainterPath feuilleDroite;
        feuilleDroite.moveTo(17, 14);
        feuilleDroite.cubicTo(18, 6, 25, 5, 28, 6);
        feuilleDroite.cubicTo(27, 13, 23, 16, 17, 14);
        painter.drawPath(feuilleDroite);
    }

    static void dessinerChampignon(QPainter& painter) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#f2d6a2"));
        painter.drawRoundedRect(QRectF(12, 15, 9, 14), 3, 3);

        QPainterPath chapeau;
        chapeau.moveTo(3, 16);
        chapeau.cubicTo(5, 3, 25, 3, 29, 16);
        chapeau.cubicTo(23, 19, 9, 19, 3, 16);
        chapeau.closeSubpath();
        painter.setBrush(QColor("#c45a45"));
        painter.drawPath(chapeau);

        painter.setBrush(QColor("#fff4e0"));
        painter.drawEllipse(QRectF(10, 9, 3, 3));
        painter.drawEllipse(QRectF(20, 7, 3, 3));
        painter.drawEllipse(QRectF(23, 13, 2, 2));
    }
};

} // namespace

RessourcesTyborWidget::RessourcesTyborWidget(QWidget* parent)
    : QWidget(parent) {
    constexpr std::array<Ressource, 4> ressources = {
        Ressource::insecte,
        Ressource::animal,
        Ressource::plante,
        Ressource::champignon
    };
    const std::array<QString, 4> noms = {
        "Insectes", "Animaux", "Plantes", "Champignons"
    };

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    auto* titre = new QLabel("Ressources de Tybor :", this);
    titre->setStyleSheet(
        "color: #20252b;"
        "font-size: 14px;"
        "font-weight: bold;"
    );
    layout->addWidget(titre);

    for (std::size_t i = 0; i < ressources.size(); ++i) {
        auto* cadre = new QFrame(this);
        cadre->setFrameShape(QFrame::StyledPanel);
        cadre->setStyleSheet(
            "QFrame { background-color: #f4f1e8; border: 1px solid #b7b7b7; }"
        );

        auto* contenu = new QHBoxLayout(cadre);
        contenu->setContentsMargins(5, 2, 5, 2);
        contenu->setSpacing(4);
        contenu->addWidget(new RessourceIcone(ressources[i], cadre));

        auto* textes = new QVBoxLayout();
        textes->setSpacing(0);
        auto* nom = new QLabel(noms[i], cadre);
        nom->setStyleSheet(
            "color: #20252b;"
            "font-size: 12px;"
            "font-weight: bold;"
        );
        textes->addWidget(nom);
        quantites[i] = new QLabel("× 0", cadre);
        quantites[i]->setStyleSheet(
            "color: #111827;"
            "font-size: 13px;"
            "font-weight: bold;"
        );
        textes->addWidget(quantites[i]);
        contenu->addLayout(textes);
        layout->addWidget(cadre);
    }

    layout->addStretch();
}

void RessourcesTyborWidget::rafraichir(const Tybor& tybor) {
    constexpr std::array<Ressource, 4> ressources = {
        Ressource::insecte,
        Ressource::animal,
        Ressource::plante,
        Ressource::champignon
    };

    for (std::size_t i = 0; i < ressources.size(); ++i) {
        quantites[i]->setText(
            QString("× %1").arg(tybor.getNombreRessource(ressources[i]))
        );
    }
}
