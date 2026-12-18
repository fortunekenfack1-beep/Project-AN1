#include "MatiereClasse.h"
#include <stdexcept>
#include <utility>

MatiereClasse::MatiereClasse(
    Matiere matiere,
    int coefficient
)
    : matiere_(std::move(matiere)),
      coefficient_(coefficient)
{
    if (coefficient_ <= 0) {
        throw std::invalid_argument(
            "le coefficient doit etre positif."
        );
    }
}

const Matiere& MatiereClasse::matiere() const {
    return matiere_;
}

int MatiereClasse::coefficient() const {
    return coefficient_;
}

void MatiereClasse::ModifierCoefficient(int nouveaucoefficient) {
    if (nouveaucoefficient <= 0) {
        throw std::invalid_argument(
            "le coefficient doit etre positif."
        );
    }


    coefficient_ = nouveaucoefficient;
}



