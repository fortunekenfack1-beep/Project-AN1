#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <stdexcept>
#include <optional>

#include "../modele/Fraction.h"
#include "../modele/Matiere.h"
#include "../modele/MatiereClasse.h"
#include "../modele/Note.h"
#include "../modele/Devoir.h"
#include "../modele/Eleve.h"
#include "../modele/Classe.h"
#include "../modele/Calculateur.h"
#include "../modele/Classement.h"
#include "../modele/Bulletin.h"


using namespace std;
int reussites = 0;
int echecs = 0;
void verifier(const string& nom, bool condition) {
    if (condition) {
        cout << "[reussi] "<< nom <<"\n";
     ++reussites ;
    } else {
        cout<< "[echec] " << nom <<"\n";
    ++echecs;
    }
}

template<typename Fonction>
void tester(const string& nom, Fonction fonction) {
    try {
    fonction();
    verifier(nom, true);
} catch( const exception& e) {
        cout << "[erreur] " << nom << " : "<< e.what() << "\n";        ++echecs;    }}

int main() {
    cout << "\n====================================\n";
    cout << "test du projet scolaire\n";
    cout << " ====================================\n\n";

    // 1. test fraction
    tester("Classe Fraction", []() {
        Fraction a(1, 2);
        Fraction b(1, 4);

        Fraction somme = a + b;
        Fraction produit = a * b;
        Fraction division = a / b;

        verifier("addition fraction",
                 somme == Fraction(3, 4));

        verifier("multiplication fraction",
                 produit == Fraction(1, 8));

        verifier("division fraction",
                 division == Fraction(2, 1));
    });

    // 2. test matiere
    tester("classe matiere", []() {
        Matiere maths("mathematiques");
        verifier("creation d’une matiere",
                 maths.nom() == "mathematiques");
    });

    // 3. test matiere classe
    tester("classe matiereclasse", []() {
        Matiere maths("mathematiques");
        MatiereClasse matiere(maths, 5);

        verifier("coefficient correct",
                 matiere.coefficient() == 5);
    });

    // 4. test eleve
    unique_ptr<Eleve> eleve;

    tester("creation d’un eleve", [&]() {
        eleve = make_unique<Eleve>(
            101,
            "KENFACK",
            "FORTUNE",
            Sexe::Feminin,
            "05/06/2008",
            "BAFOUSSAM",
            "Terminale C"
        );

        verifier("numero de l’eleve",
                 eleve->num() == 101);

        verifier("nom de l’eleve",
                 eleve->nom() == "ngono");
        verifier("prenom de l’eleve", 
                eleve->prenom() =="mairie");
        verifier("sexe de l’eleve",
                 eleve->sexe() == Sexe::Feminin);
    });

    // 5. test classe
    Classe classe("terminale c");

    tester("creation de la classe", [&]() {
        verifier("nom de la classe",
                 classe.nom() == "terminale c");

        classe.ajoutereleve(std::move(eleve));

        verifier("ajout de l’eleve",
                 classe.trouvereleve(101) != nullptr);
    });

    // 6. test ajout des matieres
    tester("ajout des matieres", [&]() {
        Matiere maths("mathematiques");
        Matiere physique("physique");
        Matiere francais("francais");

        classe.ajoutermatiere(MatiereClasse(maths, 5));
        classe.ajoutermatiere(MatiereClasse(physique, 4));
        classe.ajoutermatiere(MatiereClasse(francais, 2));

        verifier("trois matieres ajoutees",
                 classe.matieres().size() == 3);
    });

    // 7. test classement
    tester("classe classement", [&]() {
        const Eleve* e = classe.trouvereleve(101);

        vector<donneeclassement> donnees = {
            {e, 14.0}
        };

        auto resultat = Classement::calculer(donnees);

        verifier("classement d’un eleve",
                 resultat.size() == 1);

        verifier("premier rang",
                 resultat[0].rang.has_value() &&
                 resultat[0].rang.value() == 1);
    });

// 8. test bulletin
tester("generation du bulletin", [&]() {
    const Eleve* e = classe.trouvereleve(101);

    Bulletin::generer(
            *e,
            classe,
            "M. tchoupo",
        "eleve serieux et applique.", 
          "bulletin_test.txt"    );
        verifier("appel de generation du bulletin",         true);    });

    // 9. resultats
cout << "\n====================================\n";
cout << " bilan des tests\n";
    cout << " ====================================\n";

    cout << "reussites : " << reussites << "\n";
    cout << "echecs    : "<< echecs << "\n";

    if (echecs == 0) {
        cout << "\ntous les tests sont reussis !\n";
    } else {
        cout << "\ncertains tests ont echoue.\n";
    }

    cout << " ====================================\n";

    return echecs == 0 ? 0 : 1;
}

