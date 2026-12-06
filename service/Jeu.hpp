#pragma once

#include <cstddef>
#include <memory>

#include "composant/Grille.hpp"
#include "service/Regle.hpp"

// Fait tourner la simulation. Ne connaît ni la console ni SFML.
class Jeu {
public:
    // La règle est fournie de l'extérieur et ne doit pas être nulle.
    Jeu(Grille grille, std::unique_ptr<Regle> regle);

    // Calcule la génération suivante. Renvoie false si la grille ne change plus.
    bool avancer();

    const Grille& grille() const { return grille_; }
    std::size_t iteration() const { return iteration_; }
    bool estStable() const { return stable_; }

private:
    Grille grille_;
    std::unique_ptr<Regle> regle_;
    std::size_t iteration_ = 0;
    bool stable_ = false;
};
