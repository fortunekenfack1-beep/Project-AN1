#pragma once

#include <optional>

#include "Fraction.h"
#include "Eleve.h"
#include "Classe.h"
#include "MatiereClasse.h"

class Calculateur {
public:

    // Moyenne d'une matière au trimestre
    static std::optional<Fraction> moyenneMatiereTrimestre(
        const Eleve& eleve,
        const MatiereClasse& matiere,
        int trimestre
    );

    // Moyenne générale pondérée du trimestre
    static std::optional<Fraction> moyenneGeneraleTrimestre(
        const Eleve& eleve,
        const Classe& classe,
        int trimestre
    );

    // Moyenne générale annuelle
    static std::optional<Fraction> moyenneAnnuelle(
        const Eleve& eleve,
        const Classe& classe
    );
};