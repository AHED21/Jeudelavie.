#include "service/TestGrille.hpp"

bool verifierGrille(Grille initiale, const Grille& attendue, std::size_t iterations, const Regle& regle) {
    for (std::size_t i = 0; i < iterations; ++i)
        if (!initiale.evoluer(regle)) break; // La grille ne change plus : inutile de continuer.
    return initiale == attendue;
}
