#pragma once
#include "modele.hpp"

class Controleur {
private:
    spectacle *modele;

public:
    Controleur(spectacle *m) : modele(m) {}

    void actionMove(orientation dir) {
        if (modele && !modele->isGameOver()) {
            modele->oneMove(dir);
        }
    }
};