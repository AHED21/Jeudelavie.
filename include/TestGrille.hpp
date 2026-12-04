#pragma once

#include <cstddef>

#include "Grille.hpp"
#include "Regle.hpp"

// Fait évoluer la grille initiale et compare le résultat à la grille attendue.
bool verifierGrille(Grille initiale, const Grille& attendue, std::size_t iterations, const Regle& regle);
