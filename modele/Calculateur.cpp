#include "Calculateur.h"

#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

// recherche une composition précise.
// nullptr signifie que la composition n’a pas été enregistrée.
static const Note* trouvernote(
    const Eleve& eleve,
    const std::string& nommatiere,
    int sequence
) {
    const Note* resultat = nullptr;

    for (const auto& note : eleve.notes()) {

        if (note->nomMatiere() == nommatiere &&
            note->sequence() == sequence) {

            if (resultat != nullptr) {
                throw std::logic_error(
                    "plusieurs notes existent pour la meme sequence."
                );
            }

            resultat = note.get();
        }
    }

    return resultat;
}


// moyenne d’une matière pour un trimestre
std::optional<Fraction> Calculateur::moyenneMatiereTrimestre(
    const Eleve& eleve,
    const MatiereClasse& matiere,
    int trimestre
) {
    if (trimestre < 1 || trimestre > 3) {
        throw std::invalid_argument("trimestre invalide.");
    }

    const std::string& nom = matiere.matiere().nom();

    int sequence1 = (trimestre - 1) * 2 + 1;
    int sequence2 = sequence1 + 1;

    const Note* note1 = trouvernote(eleve, nom, sequence1);
    const Note* note2 = trouvernote(eleve, nom, sequence2);

    // une composition non enregistrée empêche le calcul.
    if (note1 == nullptr || note2 == nullptr) {
        return std::nullopt;
    }

    // une absence enregistrée vaut 1/20.
    Fraction valeur1(
        note1->centiemes().value_or(100),
        100
    );

    Fraction valeur2(
        note2->centiemes().value_or(100),
        100
    );

    // moyenne des deux séquences.
    return (valeur1 + valeur2) / Fraction(2, 1);
}


// moyenne générale pondérée du trimestre
std::optional<Fraction> Calculateur::moyenneGeneraleTrimestre(
    const Eleve& eleve,
    const Classe& classe,
    int trimestre
) {
    if (trimestre < 1 || trimestre > 3) {
        throw std::invalid_argument("trimestre invalide.");
    }

    Fraction totalpondere(0, 1);
    long long totalcoefficients = 0;

    for (const auto& matiere : classe.matieres()) {

        auto moyenne = moyenneMatiereTrimestre(
            eleve,
            matiere,
            trimestre
        );

        // toutes les matières doivent être complètes.
        if (!moyenne.has_value()) {
            return std::nullopt;
        }

        int coefficient = matiere.coefficient();

        totalpondere = totalpondere +
            (moyenne.value() * Fraction(coefficient, 1));

        totalcoefficients += coefficient;
    }

    if (totalcoefficients == 0) {
        return std::nullopt;
    }

    return totalpondere / Fraction(totalcoefficients, 1);
}


// moyenne générale annuelle
std::optional<Fraction> Calculateur::moyenneAnnuelle(
    const Eleve& eleve,
    const Classe& classe
) {
    Fraction total(0, 1);

    for (int trimestre = 1; trimestre <= 3; ++trimestre) {

        auto moyenne = moyenneGeneraleTrimestre(
            eleve,
            classe,
            trimestre
        );

        // les trois trimestres doivent être complets.
        if (!moyenne.has_value()) {
            return std::nullopt;
        }

        total = total + moyenne.value();
    }

    return total / Fraction(3, 1);
}

