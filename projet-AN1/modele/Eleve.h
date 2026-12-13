#pragma once 
#include<string>
#include<memory>
#include<optional>
#include<vector>
#include"Note.h"
class Eleve {
  public :
  Eleve(int num , std::string nom , std::string prenom);
  int num() const { return num_ ;}  
  const std::string& nom() const { return nom_ ;}
  const std::string& prenom() const { return prenom_ ;}
   void ajouterNote( std::unique_ptr<Note> note);
   void supprimerNote( std::string nomMatiere , int sequence  ) ;
   std::optional<int> noteDe(std::string nomMatiere , int sequence);
   int nombreNotes() const { return static_cast<int>(notes_.size());}
   private:
   int num_ ;
   std::string nom_  , prenom_;
   std::vector<std::unique_ptr<Note>> notes_;
   
};
