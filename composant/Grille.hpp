#pragma once

#include <cstddef>
#include <vector>

#include "composant/Cellule.hpp"

class Regle;

// Grille à bords fermés avec évolution en deux temps.
class Grille {
public:
    static constexpr std::size_t nombreMaxCellules = 25000000;

    Grille(std::size_t lignes, std::size_t colonnes);

    std::size_t lignes() const { return lignes_; }
    std::size_t colonnes() const { return colonnes_; }

    bool estVivante(std::size_t ligne, std::size_t colonne) const;
    void definir(std::size_t ligne, std::size_t colonne, bool vivante);
    int voisinsVivants(std::size_t ligne, std::size_t colonne) const;

    bool evoluer(const Regle& regle);

    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const { return !(*this == autre); }

private:
    std::size_t index(std::size_t ligne, std::size_t colonne) const;
    int compterVoisins(std::size_t ligne, std::size_t colonne) const;

    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<Cellule> cellules_;
};