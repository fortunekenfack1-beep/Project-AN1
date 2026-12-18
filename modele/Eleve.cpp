#include"Eleve.h"
#include<stdexcept>
#include<utility>
#include<string>
#include<optional>
#include<memory>
#include<vector>
//constructeur
Eleve::Eleve(
int num ,
 std::string nom ,
 std::string prenom ,
 Sexe sexe ,
 std::string dateNaissance ,
 std::string lieuNaissance,
 std::string classe ,
 std::optional <std::string> nomTuteur ,
 std::optional <std::string> telephoneTuteur
 )
 : num_(num),
 nom_(std::move(nom)),
 prenom_(std::move(prenom)),
 sexe_(sexe),
 dateNaissance_(std::move(dateNaissance)),
 lieuNaissance_(std::move(lieuNaissance)),
 classe_(std::move(classe)),
 nomTuteur_(std::move(nomTuteur)),
 telephoneTuteur_(std::move(telephoneTuteur))
  { 
 if(num_ <= 0){
     throw std::invalid_argument("numero invalide");
 }
 if(nom_.empty() || prenom_.empty()){
     throw std::invalid_argument("Nom ou prenom vide");
 }
  }
  void Eleve::ajouterNote(std::unique_ptr<Note> note){
      if(!note){
          throw std::invalid_argument("Note invalide");
      }
      notes_.push_back(std::move(note)) ;
  }
  void Eleve::supprimerNote( const std::string& nomMatiere , int sequence){
      for(auto it = notes_.begin(); it !=notes_.end() ; ++it){
          if((*it)->nomMatiere() == nomMatiere && (*it)->sequence() == sequence){
              notes_.erase(it);
              return ;
          }
          
      }
  }
      const std::vector<std::unique_ptr<Note>>& Eleve::notes() const {
          return notes_;
      }
  std::optional<int> Eleve::noteDe(std::string nomMatiere, int sequence)const 
  {
      for(const auto& note : notes_){
          if(note -> nomMatiere() == nomMatiere && note->sequence() == sequence){
              return note->centiemes();
          }
      }
      return std::nullopt ;
  }
 
 
 
 
 
 
 
 
 