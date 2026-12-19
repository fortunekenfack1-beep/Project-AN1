

#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <stdexcept>
#include <fstream>
#include <cstdio>
#include <optional>
#include <utility>
#include "../modele/Fraction.h"
#include "../modele/Devoir.h"
#include "../modele/Matiere.h"
#include "../modele/MatiereClasse.h"
#include "../modele/Note.h"
#include "../modele/Eleve.h"
#include "../modele/Classe.h"
#include "../modele/Calculateur.h"
#include "../modele/Classement.h"
#include "../modele/Bulletin.h"

using namespace std;

// ==========================================
// SYSTEME DE TEST
// ==========================================

int reussites = 0;
int echecs = 0;

void verifier(const string& nom, bool condition) {
    if (condition) {
        cout << "[REUSSI] " << nom << '\n';
        ++reussites;
    } else {
        cout << "[ECHEC] " << nom << '\n';
        ++echecs;
    }
}

void tester(const string& nom, const function<void()>& fonction) {
    cout << "\n--- " << nom << " ---\n";

    try {
        fonction();
    }
    catch (const exception& e) {
        cout << "[EXCEPTION] " << e.what() << '\n';
        ++echecs;
    }
    catch (...) {
        cout << "[EXCEPTION] Erreur inconnue\n";
        ++echecs;
    }
}

// ==========================================
// CREATION DES NOTES
// ==========================================

// centiemes : 1200 signifie 12/20
void ajouterComposition(
    Eleve& eleve,
    const string& matiere,
    int sequence,
    int centiemes
) {
    eleve.ajouterNote(
        make_unique<Devoir>(
            eleve.num(),
            matiere,
            sequence,
            centiemes
        )
    );
}

// ==========================================
// TEST 1 : FRACTIONS
// ==========================================

void testerFractions() {
    Fraction a(1, 2);
    Fraction b(1, 4);

    verifier("Addition des fractions",
             (a + b) == Fraction(3, 4));

    verifier("Multiplication des fractions",
             (a * b) == Fraction(1, 8));

    verifier("Division des fractions",
             (a / b) == Fraction(2, 1));

    verifier("Comparaison inferieure",
             Fraction(1, 4) < Fraction(1, 2));

    verifier("Comparaison egalite",
             Fraction(2, 4) == Fraction(1, 2));
}

// ==========================================
// TEST 2 : MATIERES
// ==========================================

void testerMatieres() {
    Matiere maths("Mathematiques");
    Matiere physique("Physique-Chimie");

    verifier("Creation de Mathematiques",
             maths.nom() == "Mathematiques");

    verifier("Creation de Physique-Chimie",
             physique.nom() == "Physique-Chimie");

    MatiereClasse matiereMaths(maths, 5);

    verifier("Coefficient de Mathematiques",
             matiereMaths.coefficient() == 5);
}

// ==========================================
// TEST 3 : ELEVES ET CLASSE
// ==========================================

void testerElevesEtClasse() {
    Classe classe("Terminale C");

    auto eleve = make_unique<Eleve>(
        101,
        "NGONO",
        "Marie",
        Sexe::Feminin,
        "15/06/2008",
        "Yaounde",
        "Terminale C"
    );

    verifier("Creation de l'eleve",
             eleve->num() == 101);

    verifier("Nom de l'eleve",
             eleve->nom() == "NGONO");

    verifier("Prenom de l'eleve",
             eleve->prenom() == "Marie");

    classe.ajoutereleve(std::move(eleve));

    verifier("Ajout de l'eleve dans la classe",
             classe.trouvereleve(101) != nullptr);

    verifier("Nombre d'eleves dans la classe",
             classe.eleves().size() == 1);

    classe.supprimereleve(101);

    verifier("Suppression de l'eleve",
             classe.trouvereleve(101) == nullptr);
}

// ==========================================
// TEST 4 : CALCULS ET BULLETINS
// ==========================================

void testerCalculsEtBulletins() {

    Classe classe("Terminale C");

    // MATIERES ET COEFFICIENTS

    Matiere maths("Mathematiques");
    Matiere physique("Physique-Chimie");
    Matiere informatique("Informatique");

    classe.ajoutermatiere(MatiereClasse(maths, 5));
    classe.ajoutermatiere(MatiereClasse(physique, 4));
    classe.ajoutermatiere(MatiereClasse(informatique, 2));

    // ELEVES

    auto marie = make_unique<Eleve>(
        101, "NGONO", "Marie", Sexe::Feminin,
        "15/06/2008", "Yaounde", "Terminale C"
    );

    auto paul = make_unique<Eleve>(
        102, "MANGA", "Paul", Sexe::Masculin,
        "12/04/2008", "Douala", "Terminale C"
    );

    auto jean = make_unique<Eleve>(
        103, "TCHOUPO", "Jean", Sexe::Masculin,
        "10/02/2008", "Bafoussam", "Terminale C"
    );

    // NOTES DE MARIE : 3 TRIMESTRES

    int notesMarie[3][3][2] = {
        {{1200, 1600}, {1000, 1400}, {1500, 1700}},
        {{1200, 1600}, {1000, 1400}, {1500, 1700}},
        {{1200, 1600}, {1000, 1400}, {1500, 1700}}
    };

    const string nomsMatieres[3] = {
        "Mathematiques",
        "Physique-Chimie",
        "Informatique"
    };

    for (int trimestre = 0; trimestre < 3; ++trimestre) {
        for (int matiere = 0; matiere < 3; ++matiere) {
            for (int sequence = 0; sequence < 2; ++sequence) {
                int numeroSequence = trimestre * 2 + sequence + 1;

                ajouterComposition(
                    *marie,
                    nomsMatieres[matiere],
                    numeroSequence,
                    notesMarie[trimestre][matiere][sequence]
                );
            }
        }
    }

    // NOTES DE PAUL : MOINS BONNES QUE MARIE

    for (int sequence = 1; sequence <= 6; ++sequence) {
        ajouterComposition(*paul, "Mathematiques", sequence, 1000);
        ajouterComposition(*paul, "Physique-Chimie", sequence, 1200);
        ajouterComposition(*paul, "Informatique", sequence, 1300);
    }

    // NOTES DE JEAN : PAS DE NOTES
    // Il doit rester sans moyenne.

    Eleve* mariePtr = marie.get();
    Eleve* paulPtr = paul.get();
    Eleve* jeanPtr = jean.get();

    classe.ajoutereleve(std::move(marie));
    classe.ajoutereleve(std::move(paul));
    classe.ajoutereleve(std::move(jean));

    // MOYENNES PAR MATIERE

    auto moyenneMaths =
        Calculateur::moyenneMatiereTrimestre(
            *mariePtr, classe.matieres()[0], 1
        );

    auto moyennePhysique =
        Calculateur::moyenneMatiereTrimestre(
            *mariePtr, classe.matieres()[1], 1
        );

    auto moyenneInfo =
        Calculateur::moyenneMatiereTrimestre(
            *mariePtr, classe.matieres()[2], 1
        );

    verifier("Moyenne mathematiques = 14",
             moyenneMaths &&
             *moyenneMaths == Fraction(14, 1));

    verifier("Moyenne physique-chimie = 12",
             moyennePhysique &&
             *moyennePhysique == Fraction(12, 1));

    verifier("Moyenne informatique = 16",
             moyenneInfo &&
             *moyenneInfo == Fraction(16, 1));

    // MOYENNE GENERALE

    auto moyenneGenerale =
        Calculateur::moyenneGeneraleTrimestre(
            *mariePtr, classe, 1
        );

    verifier("Moyenne generale = 150/11",
             moyenneGenerale &&
             *moyenneGenerale == Fraction(150, 11));

    // MOYENNE ANNUELLE

    auto moyenneAnnuelle =
        Calculateur::moyenneAnnuelle(
            *mariePtr, classe
        );

    verifier("Calcul de la moyenne annuelle",
             moyenneAnnuelle &&
             *moyenneAnnuelle == Fraction(150, 11));

    // ELEVE SANS MOYENNE

    auto moyenneJean =
        Calculateur::moyenneGeneraleTrimestre(
            *jeanPtr, classe, 1
        );

    verifier("Eleve sans notes : aucune moyenne",
             !moyenneJean);

    // CLASSEMENT

    vector<donneeclassement> donnees = {
        {mariePtr, moyenneGenerale->arrondiCentieme()},
        {paulPtr, Calculateur::moyenneGeneraleTrimestre(
            *paulPtr, classe, 1)->arrondiCentieme()},
        {jeanPtr, nullopt}
    };

    auto classement = Classement::calculer(donnees);

    verifier("Classement : trois eleves",
             classement.size() == 3);

    verifier("Marie est premiere",
             classement[0].eleve->num() == 101);

    verifier("Jean est sans rang",
             !classement[2].rang);

    // GENERATION DU BULLETIN

    const string chemin = "bulletin_test.txt";

    Bulletin::generer(
        *mariePtr,
        classe,
        "Professeur titulaire",
        "Excellent travail",
        chemin
    );

    ifstream fichier(chemin);

    verifier("Creation du fichier bulletin",
             fichier.is_open());

    string contenu;
    string ligne;

    while (getline(fichier, ligne)) {
        contenu += ligne + "\n";
    }

    fichier.close();

    verifier("Bulletin contient le nom de l'eleve",
             contenu.find("NGONO") != string::npos);

    verifier("Bulletin contient les mathematiques",
             contenu.find("Mathematiques") != string::npos);

    verifier("Bulletin contient une moyenne",
             contenu.find("14") != string::npos);

    verifier("Bulletin contient l'appreciation",
             contenu.find("Excellent travail") != string::npos);

    cout << "\nBulletin genere : " << chemin << '\n';
}

// ==========================================
// PROGRAMME PRINCIPAL DES TESTS
// ==========================================

int main() {

    cout << "\n";
    cout << "========================================\n";
    cout << "     TEST GENERAL - GESTION SCOLAIRE\n";
    cout << "========================================\n";

    tester("FRACTIONS", testerFractions);
    tester("MATIERES", testerMatieres);
    tester("ELEVES ET CLASSES", testerElevesEtClasse);
    tester("CALCULS ET BULLETINS", testerCalculsEtBulletins);

    cout << "\n";
    cout << "========================================\n";
    cout << "             BILAN FINAL\n";
    cout << "========================================\n";

    cout << "Tests reussis : " << reussites << '\n';
    cout << "Tests echoues : " << echecs << '\n';

    if (echecs == 0) {
        cout << "\nTOUS LES TESTS SONT REUSSIS !\n";
    } else {
        cout << "\nCERTAINS TESTS ONT ECHOUE.\n";
    }

    cout << "========================================\n";

    return echecs == 0 ? 0 : 1;
}
