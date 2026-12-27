#include"GestionFichier.h"
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "../modele/Classe.h"
#include "../modele/Eleve.h"
#include "../modele/Matiere.h"
#include "../modele/MatiereClasse.h"
#include "../modele/Devoir.h"


using namespace std;


// ==========================================
// SAUVEGARDE D'UNE CLASSE
// ==========================================

bool GestionFichiers::sauvegarderClasse(
    const Classe& classe,
    const string& chemin
) {
    ofstream fichier(chemin);

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir le fichier." << endl;
        return false;
    }

    // 1. Nom de la classe
    fichier << "CLASSE\n";
    fichier << classe.nom() << '\n';

    // 2. Matières
    fichier << "MATIERES\n";
    fichier << classe.matieres().size() << '\n';

    for (const auto& matiere : classe.matieres()) {
        fichier << matiere.matiere().nom()
                << ' '
                << matiere.coefficient()
                << '\n';
    }

    // 3. Élèves
    fichier << "ELEVES\n";
    fichier << classe.eleves().size() << '\n';

    for (const auto& eleve : classe.eleves()) {
        fichier << eleve->num() << '\n';
        fichier << eleve->nom() << '\n';
        fichier << eleve->prenom() << '\n';
        fichier << static_cast<int>(eleve->sexe()) << '\n';
        fichier << eleve->dateNaissance() << '\n';
        fichier << eleve->lieuNaissance() << '\n';
        fichier << eleve->classe() << '\n';

        // Nombre de notes
        fichier << eleve->notes().size() << '\n';

        for (const auto& note : eleve->notes()) {
            fichier << note->nomMatiere() << '\n';
            fichier << note->sequence() << '\n';
            fichier << note->centiemes().value_or(-1) << '\n';
        }
    }

    fichier.close();

    if (!fichier) {
        cerr << "Erreur pendant l'ecriture du fichier." << endl;
        return false;
    }

    return true;
}


// ==========================================
// CHARGEMENT D'UNE CLASSE
// ==========================================

bool GestionFichiers::chargerClasse(
    Classe& classe,
    const string& chemin
) {
    ifstream fichier(chemin);

    if (!fichier.is_open()) {
        cerr << "Erreur : impossible d'ouvrir le fichier." << endl;
        return false;
    }

    string etiquette;
    string nomClasse;

    // 1. Vérification de la classe
    if (!getline(fichier, etiquette) || etiquette != "CLASSE") {
        cerr << "Erreur : en-tete CLASSE invalide." << endl;
        return false;
    }

    if (!getline(fichier, nomClasse)) {
        cerr << "Erreur : nom de classe absent." << endl;
        return false;
    }

    if (nomClasse != classe.nom()) {
        cerr << "Erreur : nom de classe different." << endl;
        return false;
    }

    // 2. Lecture des matières
    if (!getline(fichier, etiquette) || etiquette != "MATIERES") {
        cerr << "Erreur : section MATIERES absente." << endl;
        return false;
    }

    size_t nombreMatieres;

    if (!(fichier >> nombreMatieres)) {
        cerr << "Erreur : nombre de matieres invalide." << endl;
        return false;
    }

    fichier.ignore(10000, '\n');

    for (size_t i = 0; i < nombreMatieres; ++i) {
        string nomMatiere;
        int coefficient;

        if (!(fichier >> nomMatiere >> coefficient)) {
            cerr << "Erreur : lecture d'une matiere impossible." << endl;
            return false;
        }

        fichier.ignore(10000, '\n');

        Matiere matiere(nomMatiere);
        MatiereClasse matiereClasse(matiere, coefficient);

        // À adapter au nom réel de ta méthode dans Classe.
        classe.ajoutermatiere(matiereClasse);
    }

    // 3. Lecture des élèves
    if (!getline(fichier, etiquette) || etiquette != "ELEVES") {
        cerr << "Erreur : section ELEVES absente." << endl;
        return false;
    }

    size_t nombreEleves;

    if (!(fichier >> nombreEleves)) {
        cerr << "Erreur : nombre d'eleves invalide." << endl;
        return false;
    }

    fichier.ignore(10000, '\n');

    for (size_t i = 0; i < nombreEleves; ++i) {
        int numero;
        int sexeEntier;
        string nom, prenom, dateNaissance;
        string lieuNaissance, nomClasseEleve;
        size_t nombreNotes;

        if (!(fichier >> numero)) return false;
        fichier.ignore(10000, '\n');

        if (!getline(fichier, nom)) return false;
        if (!getline(fichier, prenom)) return false;

        if (!(fichier >> sexeEntier)) return false;
        fichier.ignore(10000, '\n');

        if (!getline(fichier, dateNaissance)) return false;
        if (!getline(fichier, lieuNaissance)) return false;
        if (!getline(fichier, nomClasseEleve)) return false;

        if (!(fichier >> nombreNotes)) return false;
        fichier.ignore(10000, '\n');

        if (sexeEntier != 0 && sexeEntier != 1) {
            cerr << "Erreur : sexe invalide." << endl;
            return false;
        }

        auto eleve = make_unique<Eleve>(
            numero,
            nom,
            prenom,
            static_cast<Sexe>(sexeEntier),
            dateNaissance,
            lieuNaissance,
            nomClasseEleve
        );

        // 4. Lecture des notes
        for (size_t j = 0; j < nombreNotes; ++j) {
            string nomMatiere;
            int sequence;
            int valeurNote;

            if (!getline(fichier, nomMatiere)) return false;
            if (!(fichier >> sequence >> valeurNote)) return false;

            fichier.ignore(10000, '\n');

            optional<int> centiemes;

            if (valeurNote >= 0) {
                centiemes = valeurNote;
            }

            auto devoir = make_unique<Devoir>(
                numero,
                nomMatiere,
                sequence,
                centiemes
            );

            eleve->ajouterNote(std::move(devoir));
        }

        classe.ajoutereleve(std::move(eleve));
    }

    if (fichier.bad()) {
        cerr << "Erreur de lecture du fichier." << endl;
        return false;
    }

    return true;
}
