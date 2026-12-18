#pragma once 
#include "Note.h"
#include<string>
class Devoir : public Note {
    public : 
    Devoir(
    int numEleve ,
    std::string nomMatiere ,
    int sequence,
    std::optional<int> centiemes);
   
    int poids() const override ;
    std::string typeNom() const override ;
};