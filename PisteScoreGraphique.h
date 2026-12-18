#pragma once

#include <QWidget>
#include <array>
#include <cstddef>

class QHBoxLayout;
class PisteScore;

class PisteScoreGraphique : public QWidget {
public:
    explicit PisteScoreGraphique(QWidget* parent = nullptr);

    void rafraichir(const PisteScore& pisteScore);

private:
    static constexpr int nombreCases = 30;
    std::array<QHBoxLayout*, nombreCases> layoutsPions{};
};
