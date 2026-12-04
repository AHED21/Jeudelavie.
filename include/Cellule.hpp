#pragma once

#include "EtatCellule.hpp"

// Une case de la grille.
// Elle change d'état en deux temps, pour que toutes les cellules d'une
// génération soient calculées à partir de la même grille.
class Cellule {
public:
    Cellule(bool vivante = false);

    bool estVivante() const { return etat_->estVivant(); }
    void definirVivante(bool vivante);

    // Calcule le prochain état sans modifier l'état actuel.
    void preparer(const Regle& regle, int voisinsVivants);
    // Applique le prochain état et dit si l'état a changé.
    bool appliquer();

private:
    const EtatCellule* etat_;
    const EtatCellule* prochain_;
};
