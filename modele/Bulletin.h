

#pragma once

#include <string>

#include"Eleve.h"
#include "Classe.h"

class Bulletin {
public:

    static void generer(
        const Eleve& eleve,
        const Classe& classe,
        const std::string& nomProfTitulaire,
        const std::string& appreciation,
        const std::string& cheminFichier
    );
};

