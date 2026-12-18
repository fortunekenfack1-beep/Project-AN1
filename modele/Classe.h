#pragma once

#include <string>
#include <vector>
#include <memory>
#include "Eleve.h"
#include "MatiereClasse.h"

class Classe {
public:
    explicit Classe(std::string nom);

    // informations sur la classe
    const std::string& nom() const;

    // gestion des eleves
    void ajoutereleve(std::unique_ptr<Eleve> eleve);
    void supprimereleve(int numero);
    Eleve* trouvereleve(int numero);
    const Eleve* trouvereleve(int numero) const;

    // gestion des matieres
    void ajoutermatiere(const MatiereClasse& matiere);
    void supprimermatiere(const std::string& nommatiere);

    // consultation des listes
    const std::vector<std::unique_ptr<Eleve>>& eleves() const;
    const std::vector<MatiereClasse>& matieres() const;

private:
    std::string nom_;

    std::vector<std::unique_ptr<Eleve>> eleves_;
    std::vector<MatiereClasse> matieres_;
};


