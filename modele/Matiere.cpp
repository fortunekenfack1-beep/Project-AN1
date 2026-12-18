#include<utility>
#include<stdexcept>
#include"Matiere.h"
Matiere::Matiere(std::string nom) 
: nom_(std::move(nom))
{
    if(nom_.empty()) {
        throw std::invalid_argument("Le nom de la matiere ne peut etre nul.");
    }
}
const std::string& Matiere::nom() const {
    return nom_;
}