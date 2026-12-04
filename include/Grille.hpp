#pragma once

#include <cstddef>
#include <vector>

#include "Cellule.hpp"

// Le plateau de jeu. Les bords sont fermés : une cellule du bord a moins de voisines.
class Grille {
public:
    static const std::size_t nombreMaxCellules = 25000000;

    Grille(std::size_t lignes, std::size_t colonnes);

    std::size_t lignes() const { return lignes_; }
    std::size_t colonnes() const { return colonnes_; }

    bool estVivante(std::size_t ligne, std::size_t colonne) const;
    void definir(std::size_t ligne, std::size_t colonne, bool vivante);
    int voisinsVivants(std::size_t ligne, std::size_t colonne) const;

    // Passe à la génération suivante et dit si au moins une cellule a changé.
    bool evoluer(const Regle& regle);

    bool operator==(const Grille& autre) const;
    bool operator!=(const Grille& autre) const { return !(*this == autre); }

private:
    // Position d'une cellule dans le tableau.
    std::size_t index(std::size_t ligne, std::size_t colonne) const;
    int compterVoisins(std::size_t ligne, std::size_t colonne) const;

    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<Cellule> cellules_;
};
