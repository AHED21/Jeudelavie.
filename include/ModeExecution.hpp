#pragma once

#include "Jeu.hpp"

// Façon de faire tourner une partie : en console ou en graphique.
class ModeExecution {
public:
    virtual ~ModeExecution() {}
    virtual void executer(Jeu& jeu) = 0;
};
