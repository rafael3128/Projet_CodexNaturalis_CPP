#pragma once

#include <QWidget>
#include <array>
#include <cstddef>

class QHBoxLayout;
class PisteScore;
class Jeu;
class Tybor;

class PisteScoreGraphique : public QWidget {
public:
    explicit PisteScoreGraphique(QWidget* parent = nullptr);

    void rafraichir(const PisteScore& pisteScore, const Jeu& jeu, const Tybor* tybor = nullptr);

private:
    static constexpr int nombreCases = 30;
    std::array<QHBoxLayout*, nombreCases> layoutsPions{};
    QHBoxLayout* layoutLegende = nullptr;
};
