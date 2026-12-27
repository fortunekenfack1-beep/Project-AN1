#pragma once
 #include<string>
 #include"../modele/Classe.h"
 class GestionFichiers {
     public :
     static bool sauvegarderClasse(
     const Classe& classe ,
     const std::string& chemin
     );
     static bool chargerClasse ( 
     Classe& classe ,
     const std::string& chemin
     );
 };