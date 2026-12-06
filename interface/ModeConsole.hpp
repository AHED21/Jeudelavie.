#pragma once

#include <cstddef>
#include <filesystem>
#include <ostream>

#include "service/EcrivainGrille.hpp"
#include "interface/ModeExecution.hpp"

// Écrit chaque itération dans un fichier du dossier <fichier>_out.
class ModeConsole : public ModeExecution {
public:
    ModeConsole(std::filesystem::path dossierSortie, std::size_t iterationsMax, std::ostream& journal);

    void executer(Jeu& jeu) override;

    // Donne le dossier de sortie : "exemples/planeur.txt" devient "exemples/planeur_out".
    static std::filesystem::path dossierPour(const std::filesystem::path& fichierEntree);

private:
    void preparerDossier() const;

    std::filesystem::path dossier_;
    std::size_t iterationsMax_;
    std::ostream& journal_;
    EcrivainGrille ecrivain_;
};
