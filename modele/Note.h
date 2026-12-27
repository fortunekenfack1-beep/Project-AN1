#pragma once
#include<optional>
#include<string>
class Note {
  public : 
  Note(int numEleve , std::string nomMatiere , int sequence , std::optional<int> centiemes);
  virtual ~Note() = default ;
  virtual int poids() const = 0 ;
  virtual std::string typeNom() const = 0 ;
  
  int numEleve() const { return numEleve_ ;}
  std::string nomMatiere() const { return nomMatiere_ ;} 
   int sequence() const { return sequence_ ;}
    int trimestre() const { return (sequence_ + 1) / 2 ;}
  std::optional<int> centiemes() const { return centiemes_ ;}
  bool estAbsente() const { return !centiemes_.has_value() ;}
  double getValeur() const ;
  private :
  int numEleve_ ;
  std::string nomMatiere_ ;
  int sequence_ ;
  std::optional<int> centiemes_ ;

};