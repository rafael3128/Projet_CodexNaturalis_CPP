cmake_minimum_required(VERSION 3.16)

project(LO21-CodexNaturalis LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(MODELE_SOURCES
    cartes.cpp
    Controleur.cpp
    Jeu.cpp
    joueur.cpp
    Plateau.cpp
    Tybor.cpp
)

add_executable(LO21-CodexNaturalis
    main.cpp
    ${MODELE_SOURCES}
)

target_include_directories(LO21-CodexNaturalis PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(LO21-CodexNaturalis-Qt
    main_qt.cpp
    FenetrePrincipale.cpp
    FenetrePrincipale.h
    PlateauGraphique.cpp
    PlateauGraphique.h
    MenuDemarrageWidget.cpp
    MenuDemarrageWidget.h
    PiocheWidget.cpp
    PiocheWidget.h
    PisteScoreGraphique.cpp
    PisteScoreGraphique.h
    RessourcesTyborWidget.cpp
    RessourcesTyborWidget.h
    cartesgraphiques.h
    cartesgraphiques.cpp
    cartes/cartes.qrc
    ${MODELE_SOURCES}
)

target_include_directories(LO21-CodexNaturalis-Qt PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(LO21-CodexNaturalis-Qt PRIVATE Qt6::Widgets)

set_target_properties(LO21-CodexNaturalis LO21-CodexNaturalis-Qt PROPERTIES
    MACOSX_BUNDLE OFF
)
