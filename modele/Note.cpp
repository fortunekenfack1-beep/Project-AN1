#include "Note.h"
#include<stdexcept>
Note :: Note(int idEleve , int idMatiere ,int sequence ,  std::optional<int> centiemes)
: idEleve_(idEleve), idMatiere_(idMatiere) ,sequence_(sequence) ,  centiemes_(centiemes){
    if(sequence_ < 1 || sequence_> 6){
    throw std:: invalid_argument("sequence 1 a 6") ;
     }
    if(centiemes_ && (*centiemes_ < 0 || *centiemes>2000)) {
        throw std:: invalid_argument("note hors de 0 a 20") ;
    }
}
