#pragma once

#include <vector>
#include <optional>

#include "Eleve.h"

// informations necessaires pour effectuer le classement
struct donneeclassement {
    const Eleve* eleve;
    std::optional<double> moyenne;
};

// resultat du classement
struct ligneclassement {
    const Eleve* eleve;
    std::optional<double> moyenne;
    std::optional<int> rang;
};

class Classement {
public:
    static std::vector<ligneclassement> calculer(
        const std::vector<donneeclassement>& donnees
    );
};

