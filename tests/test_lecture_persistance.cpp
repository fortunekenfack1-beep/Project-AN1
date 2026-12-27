#include <iostream>
#include <string>

#include "Classe.h"
#include "Eleve.h"
#include "Note.h"
#include "GestionFichier.h"

using namespace std;

int main()
{
    cout << "=== TEST DE LECTURE PERSISTANTE ===\n";

    Classe classe("Terminale C");

    const string chemin = "donnees/classe_test.txt";

    // Charger les données sauvegardées
    if (!GestionFichiers::chargerClasse(classe, chemin))
    {
        cerr << "ECHEC : chargement impossible.\n";
        return 1;
    }

    cout << "SUCCES : classe rechargee.\n";

    // Afficher les matières et les élèves
    cout << "\nNombre de matieres : "
         << classe.matieres().size() << '\n';

    cout << "Nombre d'eleves : "
         << classe.eleves().size() << '\n';

    for (const auto& eleve : classe.eleves())
    {
        cout << "\nNumero : " << eleve->num() << '\n';
        cout << "Nom : " << eleve->nom() << '\n';
        cout << "Prenom : " << eleve->prenom() << '\n';

        for (const auto& note : eleve->notes())
        {
            cout << "Matiere : " << note->nomMatiere() << '\n';

            if (note->estAbsente())
            {
                cout << "Statut : ABSENT\n";
            }
            else
            {
                cout << "Note : "
                     << note->centiemes().value() / 100.0
                     << "/20\n";
            }
        }
    }

    cout << "\nFIN DU TEST DE LECTURE.\n";

    return 0;
}





