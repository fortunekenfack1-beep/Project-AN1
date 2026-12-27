#include "Note.h"
#include<stdexcept>
#include<utility>
Note :: Note(int numEleve , std::string nomMatiere ,int sequence ,  std::optional<int> centiemes)
: numEleve_(numEleve), nomMatiere_(std::move(nomMatiere)) ,sequence_(sequence) ,  centiemes_(centiemes){
    if(numEleve_<= 0){ 
        throw std::invalid_argument("Numero eleve invalide") ;
    }
    
    if(sequence_ < 1 || sequence_> 6){
    throw std:: invalid_argument("sequence 1 a 6") ;
     }
     if(nomMatiere_.empty()) {
         throw std::invalid_argument(" Nom de la matiere vide") ;
     }
    if(centiemes_ && (*centiemes_ < 0 || *centiemes>2000)) {
        throw std:: invalid_argument("note hors de 0 a 20") ;
    }
}
double Note::getValeur() const {
    if(!centiemes_.has_value()){
        return 0.0 ;
    }
    return centiemes_.value() /100.0 ;
}
