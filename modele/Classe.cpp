#include "Classe.h"
#include <stdexcept>
#include <utility>

// constructeur
Classe::Classe(std::string nom)
    : nom_(std::move(nom))
{
    if (nom_.empty()) {
        throw std::invalid_argument(
            "le nom de la classe ne peut pas etre vide."
        );
    }
}

// retourne le nom de la classe
const std::string& Classe::nom() const {
    return nom_;
}

// ajouter un eleve
void Classe::ajoutereleve(std::unique_ptr<Eleve> eleve) {
    if (!eleve) {
        throw std::invalid_argument("eleve invalide.");
    }

    if (trouvereleve(eleve->num()) != nullptr) {
        throw std::invalid_argument(
            "ce numero d’eleve existe deja dans cette classe."
        );
    }

    eleves_.push_back(std::move(eleve));
}

// supprimer un eleve par son numero
void Classe::supprimereleve(int numero) {
    for (auto it = eleves_.begin(); it != eleves_.end(); ++it) {
        if ((*it)->num() == numero) {
            eleves_.erase(it);
            return;
        }
    }
}

// rechercher un eleve
Eleve* Classe::trouvereleve(int numero) {
    for (const auto& eleve : eleves_) {
        if (eleve->num() == numero) {
            return eleve.get();
        }
    }

    return nullptr;
}

// version pour un objet constant
const Eleve* Classe::trouvereleve(int numero) const {
    for (const auto& eleve : eleves_) {
        if (eleve->num() == numero) {
            return eleve.get();
        }
    }

    return nullptr;
}

// ajouter une matiere
void Classe::ajoutermatiere(const MatiereClasse& matiere) {
    for (const auto& m : matieres_) {
        if (m.matiere().nom() == matiere.matiere().nom()) {
            throw std::invalid_argument(
                "cette matiere existe deja dans la classe."
            );
        }
    }

    matieres_.push_back(matiere);
}

// supprimer une matiere par son nom
void Classe::supprimermatiere(const std::string& nommatiere) {
    for (auto it = matieres_.begin(); it != matieres_.end(); ++it) {
        if (it->matiere().nom() == nommatiere) {
            matieres_.erase(it);
            return;
        }
    }
}

// consulter les eleves
const std::vector<std::unique_ptr<Eleve>>& Classe::eleves() const {
    return eleves_;
}

// consulter les matieres
const std::vector<MatiereClasse>& Classe::matieres() const {
    return matieres_;
}

