#pragma once

#include <filesystem>
#include <istream>
#include <stdexcept>

#include "composant/Grille.hpp"

// Erreur levée quand le fichier d'entrée est mal écrit.
class ErreurFormat : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Construit une grille à partir d'un fichier : "lignes colonnes", puis la matrice de 0 et de 1.
class LecteurGrille {
public:
    Grille lire(std::istream& flux) const;
    Grille lireFichier(const std::filesystem::path& chemin) const;
};
