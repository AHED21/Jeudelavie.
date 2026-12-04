#pragma once

// Règle d'évolution des cellules.
class Regle {
public:
    virtual ~Regle() {}

    // Une cellule vivante reste-t-elle vivante ?
    virtual bool survit(int voisinsVivants) const = 0;
    // Une cellule morte devient-elle vivante ?
    virtual bool nait(int voisinsVivants) const = 0;
};

// Les règles de Conway.
class RegleConway : public Regle {
public:
    bool survit(int voisinsVivants) const override { return voisinsVivants == 2 || voisinsVivants == 3; }
    bool nait(int voisinsVivants) const override { return voisinsVivants == 3; }
};
