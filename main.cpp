#include <cstdlib>
#include <iostream>

#include "Controleur.h"

int main() {
    try {
        Controleur controleur;
        controleur.lancerApplication();
        return 0;
    }
    catch (const ExceptionGrave& e) {
        std::cerr << "Erreur critique : " << e.getMessage() << std::endl;
        return EXIT_FAILURE;
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}
