#pragma once

#include <QWidget>
#include <array>

class QLabel;
class Tybor;

class RessourcesTyborWidget : public QWidget {
public:
    explicit RessourcesTyborWidget(QWidget* parent = nullptr);

    void rafraichir(const Tybor& tybor);

private:
    std::array<QLabel*, 4> quantites{};
};
