#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

#include "composant/Grille.hpp"

// Dessine un carré blanc par cellule vivante.
// Une cellule mesure une unité : c'est la vue de la fenêtre qui met à l'échelle.
class VueGrille : public sf::Drawable {
public:
    // Reconstruit les carrés. À appeler quand la grille a changé.
    void actualiser(const Grille& grille, float marge);

private:
    void draw(sf::RenderTarget& cible, sf::RenderStates etats) const override;

    std::vector<sf::RectangleShape> carres_;
};
