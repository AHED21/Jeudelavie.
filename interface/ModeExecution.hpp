#pragma once

#include "service/Jeu.hpp"

// Façon de faire tourner une partie : en console ou en graphique.
class ModeExecution {
public:
    virtual ~ModeExecution() {}
    virtual void executer(Jeu& jeu) = 0;
};
