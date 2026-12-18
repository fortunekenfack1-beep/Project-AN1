#include "Bulletin.h"
#include "Calculateur.h"

#include <fstream>
#include <stdexcept>
#include <string>
static std::string affichersexe(Sexe sexe){
   switch(sexe) {
       case Sexe::Masculin:
       return "MASCULIN";
       case Sexe::Feminin:
       return "FEMININ";
       default:
       return "Non renseigner";
   }
}

static std::string afficherMoyenne(
    const std::optional<Fraction>& moyenne
) {
    if (!moyenne.has_value()) {
        return "Non disponible";
    }

    return moyenne->enTexte();
}

void Bulletin::generer(
    const Eleve& eleve,
    const Classe& classe,
    const std::string& nomProfTitulaire,
    const std::string& appreciation,
    const std::string& cheminFichier
) {
    std::ofstream fichier(cheminFichier);

    if (!fichier.is_open()) {
        throw std::runtime_error(
            "Impossible de creer le bulletin."
        );
    }

    fichier << "========================================\n";
    fichier << "             BULLETIN SCOLAIRE\n";
    fichier << "========================================\n\n";

    // Informations de l'élève
    fichier << "INFORMATIONS DE L'ELEVE\n";
    fichier << "----------------------------------------\n";

    fichier << "Numero : " << eleve.num() << '\n';
    fichier << "Nom : " << eleve.nom() << '\n';
    fichier << "Prenom : " << eleve.prenom() << '\n';
    fichier << "Date naissance : " << eleve.dateNaissance() << '\n';
    fichier << "Lieu de naissance : " << eleve.lieuNaissance() << '\n';
    fichier << "Sexe : " << affichersexe(eleve.sexe()) << '\n';
    fichier << "Classe : " << classe.nom() << '\n';

    fichier << "Professeur titulaire : "
            << nomProfTitulaire << "\n\n";

    // Résultats par matière
    fichier << "RESULTATS PAR MATIERE\n";
    fichier << "----------------------------------------\n";

    for (const auto& matiere : classe.matieres()) {

        fichier << "\nMatiere : "
                << matiere.matiere().nom() << '\n';

        fichier << "Coefficient : "
                << matiere.coefficient() << '\n';

        for (int trimestre = 1; trimestre <= 3; ++trimestre) {

            auto moyenne =
                Calculateur::moyenneMatiereTrimestre(
                    eleve,
                    matiere,
                    trimestre
                );

            fichier << "Trimestre " << trimestre << " : "
                    << afficherMoyenne(moyenne)
                    << "/20\n";
        }
    }

    // Moyennes générales
    fichier << "\nMOYENNES GENERALES\n";
    fichier << "----------------------------------------\n";

    for (int trimestre = 1; trimestre <= 3; ++trimestre) {

        auto moyenne =
            Calculateur::moyenneGeneraleTrimestre(
                eleve,
                classe,
                trimestre
            );

        fichier << "Trimestre " << trimestre << " : "
                << afficherMoyenne(moyenne)
                << "/20\n";
    }

    // Moyenne annuelle
    auto annuelle =
        Calculateur::moyenneAnnuelle(eleve, classe);

    fichier << "\nMOYENNE GENERALE ANNUELLE\n";
    fichier << "----------------------------------------\n";

    fichier << afficherMoyenne(annuelle) << "/20\n";

    // Appréciation
    fichier << "\nAPPRECIATION DU PROFESSEUR TITULAIRE\n";
    fichier << "----------------------------------------\n";

    fichier << appreciation << "\n\n";

    // Signature
    fichier << "Professeur titulaire : "
            << nomProfTitulaire << '\n';

    fichier << "\nSignature : __________________________\n";

    fichier << "\n========================================\n";
    fichier << "              FIN DU BULLETIN\n";
    fichier << "========================================\n";

    fichier.close();
}
