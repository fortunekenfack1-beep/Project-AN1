#pragma once 
#include "Matiere.h" 
class MatiereClasse {
  public :
  MatiereClasse(Matiere matiere , int coefficient);
  const Matiere& matiere() const ;
  int coefficient() const;
  void ModifierCoefficient(int nouveauCoefficient);
  private :
  Matiere matiere_ ;
  int coefficient_ ;
    
};