#pragma once

#include <chrono>
#include <cstddef>
#include <filesystem>
#include <string>
#include <vector>

enum class Mode { Console, Graphique, Verification, Aide };

// Les choix passés sur la ligne de commande.
struct Options {
    Mode mode = Mode::Console;
    std::filesystem::path fichierEntree;
    std::filesystem::path fichierAttendu;
    std::size_t iterations = 100;
    std::chrono::milliseconds delai{200};

    // Lit les arguments. Lève une erreur s'ils sont incorrects.
    static Options analyser(const std::vector<std::string>& arguments);
    static std::string aide();
};
