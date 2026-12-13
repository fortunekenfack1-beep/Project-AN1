#pragma once
#include<optional>
#include<string>
class Note {
  public : 
  Note(int idEleve , int idMatiere , int sequence , std::optional<int> centiemes);
  virtual ~Note() = default ;
  virtual int poids() const = 0 ;
  virtual std::string typeNom() const = 0 ;
  int idEleve() const { return idEleve_ ;}
  int idMatiere() const { return idMatiere_ ;} 
   int sequence() const { return sequence_ ;}
    int trimestre() const { return (sequence_ + 1) / 2 ;}
  std::optional<int> centiemes() const { return centiemes_ ;}
  bool estAbsente() const { return !centiemes_.has_value() ;}
  private :
  int idEleve_ ;
  int idMatiere_ ;
  int sequence_ ;
  std::optional<int> centiemes_ ;
};