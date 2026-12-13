#pragma once
#include<optional>
#include<string>

struct ResultatSaisie {
  bool ok ;
  std::optional<int> centiemes ;
  std::string erreur ; 
};
inline ResultatSaisie lireNote(const std::string& texte , bool absente) {
    if(absente) return { true , std::nullopt ,"" };
    if(texte.empty()) return { false , std::nullopt , "note vide"} ;
    int entier = 0 , dec = 0 , nbDec = 0 ;
    bool virgule = false , chiffre = false ;
    for(char c : texte) {
        if(c == ','|| c == '.'){
            if(virgule) return{ false , std::nullopt , "format invalide"};
            virgule = true ; 
        } else if ( c >= '0' && c <= '9'){
            chiffre = true ;
            if(!virgule){
                entier = entier * 10 + (c - '0') ;
                if(entier > 100) return { false , std::nullopt , "entre 0 et 20"} ;
            } 
            } else {
                return { false , std::nullopt , ""} ;
            }
      
        return { true , cent , ""};
    }