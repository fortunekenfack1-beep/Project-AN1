#include "Classement.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>

std::vector<ligneclassement> Classement::calculer(
    const std::vector<donneeclassement>& donnees
) {
    std::vector<ligneclassement> resultat;

    // recuperer les donnees des eleves
    for (const auto& donnee : donnees) {
        if (donnee.eleve == nullptr) {
            throw std::invalid_argument("eleve invalide.");
        }

        if (donnee.moyenne.has_value() &&
            donnee.moyenne.value() < 0.0) {
            throw std::invalid_argument("moyenne invalide.");
        }

        resultat.push_back({
            donnee.eleve,
            donnee.moyenne,
            std::nullopt
        });
    }

    // trier les eleves
    std::sort(
        resultat.begin(),
        resultat.end(),
        [](const ligneclassement& a,
           const ligneclassement& b) {

            // les eleves avec moyenne passent en premier
            if (a.moyenne.has_value() != b.moyenne.has_value()) {
                return a.moyenne.has_value();
            }

            // les eleves sans moyenne sont tries alphabetiquement
            if (!a.moyenne.has_value()) {
                if (a.eleve->nom() != b.eleve->nom()) {
                    return a.eleve->nom() < b.eleve->nom();
                }

                return a.eleve->prenom() < b.eleve->prenom();
            }

            // moyenne decroissante
            if (a.moyenne.value() != b.moyenne.value()) {
                return a.moyenne.value() > b.moyenne.value();
            }

            // en cas d’egalite : ordre alphabetique
            if (a.eleve->nom() != b.eleve->nom()) {
                return a.eleve->nom() < b.eleve->nom();
            }

            return a.eleve->prenom() < b.eleve->prenom();
        }
    );

    // attribuer les rangs
    int rangactuel = 0;
    std::optional<double> dernieremoyenne;

    for (std::size_t i = 0; i < resultat.size(); ++i) {

        // les eleves sans moyenne n’ont pas de rang
        if (!resultat[i].moyenne.has_value()) {
            continue;
        }

        // nouvelle moyenne differente : nouveau rang
        if (!dernieremoyenne.has_value() ||
            resultat[i].moyenne.value() != dernieremoyenne.value()) {

            rangactuel = static_cast<int>(i) + 1;
            dernieremoyenne = resultat[i].moyenne;
        }

        resultat[i].rang = rangactuel;
    }

    return resultat;
}


