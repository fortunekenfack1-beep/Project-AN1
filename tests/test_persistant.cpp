#include <iostream>
#include <memory>
#include <optional>
#include <string>

#include "../modele/Classe.h"
#include "../modele/Eleve.h"
#include "../modele/MatiereClasse.h"
#include "../modele/Note.h"
#include "../modele/Devoir.h"
#include "../stockage/GestionFichier.h"

using namespace std;

int main()
{
    cout << "=== TEST DE PERSISTANCE ===\n";

    Classe classe("Terminale C");

    // Création et ajout de la matière
    Matiere matierePhysique("Physique");
    MatiereClasse Physique(matierePhysique, 4);
    classe.ajoutermatiere(Physique);

    // Premier élève
    auto eleve1 = make_unique<Eleve>(
        10,
        "KENFACK",
        "FORTUNE",
        Sexe::Feminin,
        "05/06/2009",
        "Bafoussam", 
        "Terminale C"
    );

    auto note1 = make_unique<Devoir>(
        10,
         "Physique",
          1, 
        optional<int>(1500)
    );

    eleve1->ajouterNote(std::move(note1));

    // Deuxième élève
    auto eleve2 = make_unique<Eleve>(
        11,
         "TSAMA",
          "DORIANE",
          Sexe::Feminin,
          "09/01/2009",
          "Yaounde",
           "Terminale C"
    );

    // nullopt représente une absence
    auto note2 = make_unique<Devoir>(
    11,
     "Physique",
     1,
     nullopt
    );

    eleve2->ajouterNote(std::move(note2));

    // Ajouter les élèves à la classe
    classe.ajoutereleve(std::move(eleve1));
    classe.ajoutereleve(std::move(eleve2));

    // Sauvegarder
    const string chemin = "donnees/classe_test.txt";

    if (!GestionFichiers::sauvegarderClasse(classe, chemin))
    {
        cerr << "ECHEC : sauvegarde impossible.\n";
        return 1;
    }

    cout << "SUCCES : classe sauvegardee.\n";
    cout << "Fermez ce programme avant de lancer le test de lecture.\n";

    return 0;
}