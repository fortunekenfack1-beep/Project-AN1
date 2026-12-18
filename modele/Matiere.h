#pragma once
#include<string>
class Matiere {
    public:
   explicit Matiere(std::string nom );
   const std::string& nom() const ;
   private :
   std::string nom_ ;  
    
};
