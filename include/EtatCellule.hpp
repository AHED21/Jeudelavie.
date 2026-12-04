#pragma once

class Regle;

// État d'une cellule : vivante ou morte.
// Les états ne contiennent aucune donnée, donc une seule instance de chaque
// suffit pour toute la grille.
class EtatCellule {
public:
    virtual ~EtatCellule() {}

    virtual bool estVivant() const = 0;
    // Demande à la règle quel sera l'état suivant.
    virtual const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const = 0;

protected:
    EtatCellule() {}
};

class EtatVivant : public EtatCellule {
public:
    // Renvoie l'unique instance de l'état vivant.
    static const EtatVivant& instance();

    bool estVivant() const override { return true; }
    const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const override;

private:
    EtatVivant() {}
};

class EtatMort : public EtatCellule {
public:
    // Renvoie l'unique instance de l'état mort.
    static const EtatMort& instance();

    bool estVivant() const override { return false; }
    const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const override;

private:
    EtatMort() {}
};
