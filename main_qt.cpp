#include <QApplication>

#include "FenetrePrincipale.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);

    FenetrePrincipale fenetre;
    fenetre.show();

    return application.exec();
}
