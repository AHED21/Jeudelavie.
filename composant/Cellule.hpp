#pragma once

#include "composant/EtatCellule.hpp"

// Une cellule de la grille avec mise à jour en deux temps.
class Cellule {
public:
    explicit Cellule(bool vivante = false);

    bool estVivante() const { return etat_->estVivant(); }
    void definirVivante(bool vivante);

    void preparer(const Regle& regle, int voisinsVivants);
    bool appliquer();

private:
    const EtatCellule* etat_;
    const EtatCellule* prochain_;
};