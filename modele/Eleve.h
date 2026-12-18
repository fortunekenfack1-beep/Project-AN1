#pragma once 
#include<string>
#include<memory>
#include<optional>
#include<vector>
#include"Note.h"
enum class Sexe {
  Masculin ,
  Feminin  
};
class Eleve {
  public :
  //declaration du constructeur 
  Eleve(int num , std::string nom 
  , std::string prenom 
  , Sexe sexe ,
  std::string dateNaissance ,
  std::string lieuNaissance,
  std::string classe ,
  std::optional <std::string> nomTuteur = std::nullopt,
  std::optional <std::string> telephoneTuteur = std::nullopt
  );
  //ascensseurs : affectation de variable
  int   num() const { return num_ ;}  
  const std::string& nom() const { return nom_ ;}
  const std::string& prenom() const { return prenom_ ;}
  Sexe sexe() const { return sexe_  ;}
  const std::string& lieuNaissance() const { return lieuNaissance_ ;}
  const std::string& dateNaissance() const { return dateNaissance_ ;}
  const std::optional<std::string>& telephoneTuteur() const ;
    const std::optional<std::string>& nomTuteur() const ;
    const std::string& classe() const { return classe_ ;}
    const std::vector<std::unique_ptr<Note>>& notes() const ;
  
  
   void ajouterNote( std::unique_ptr<Note> note);
   void supprimerNote( const std::string& nomMatiere , int sequence  ) ;
   
   std::optional<int> noteDe(std::string nomMatiere , int sequence) const;
   int nombreNotes() const { return static_cast<int>(notes_.size());}
   private:
   int num_ ;
   Sexe sexe_ ;
   std::string nom_  , prenom_ , lieuNaissance_ , classe_ , dateNaissance_;
   std::vector<std::unique_ptr<Note>> notes_;
   std::optional<std::string> telephoneTuteur_ , nomTuteur_ ;
   
};
