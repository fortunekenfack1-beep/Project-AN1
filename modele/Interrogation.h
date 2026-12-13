#pragma once 
#include "Note.h"
class Interrogation : public Note {
    public : 
    using Note :: Note ;
    int poids() const override { return 1 ;}
    std::string typeNom() const override { return  "Interrogation" ;}
};
