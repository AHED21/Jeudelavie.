#pragma once

class Regle;

// État d'une cellule (singleton partagé, sans données propres).
class EtatCellule {
public:
    virtual ~EtatCellule() = default;

    virtual bool estVivant() const = 0;
    virtual const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const = 0;

protected:
    EtatCellule() = default;
};

class EtatVivant final : public EtatCellule {
public:
    static const EtatVivant& instance();
    bool estVivant() const override { return true; }
    const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const override;

private:
    EtatVivant() = default;
};

class EtatMort final : public EtatCellule {
public:
    static const EtatMort& instance();
    bool estVivant() const override { return false; }
    const EtatCellule& suivant(const Regle& regle, int voisinsVivants) const override;

private:
    EtatMort() = default;
};