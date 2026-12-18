#include<utility>
#include"Devoir.h"
Devoir::Devoir( 
int numEleve ,
   std::string nomMatiere ,
   int sequence,
   std::optional<int> centiemes)
   : Note(
   numEleve,
   std::move(nomMatiere),
   sequence ,
   centiemes)
   {
       
   }
   int Devoir::poids() const { return 1 ;}
   std::string Devoir::typeNom() const { return "Devoir" ;}