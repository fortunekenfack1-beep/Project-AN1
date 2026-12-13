#pragma once 
#include "Note.h"
class Composition : public Note {
    public : 
    using Note :: Note ;
    int poids() const override { return 2 ;}
    std::string typeNom() const override { return  "Composition" ;}
};