#include <iostream>
#include <stdexcept>
#include "../modele/Fraction.h"
#include "../modele/Devoir.h"
#include "../modele/Composition.h"
#include "../modele/Interrogation.h"


static int total = 0, reussis = 0;

void verifier(const std::string& nom, bool condition) {
    ++total;
    if (condition) ++reussis;
    std::cout << nom << " -> " << (condition ? "OK" : "ECHEC") << "\n";
}

int main() {
    verifier("12,345 -> 12,35", Fraction(2469, 200).enTexte() == "12,35");
    verifier("1/3 -> 0,33", Fraction(1, 3).enTexte() == "0,33");
    verifier("5 -> 5,00", Fraction(5, 1).enTexte() == "5,00");
    verifier("6/8 == 3/4", Fraction(6, 8) == Fraction(3, 4));

    bool erreur = false;
    try { Fraction f(1, 0); }
    catch (const std::invalid_argument&) { erreur = true; }
    verifier("denominateur 0 refuse", erreur);
    
    Devoir d(1, 1, 1250);
    Composition c(1, 1, std::nullopt);
    verifier("devoir poids 1", d.poids() == 1);
    verifier("composition poids 2", c.poids() == 2);
    verifier("absente != zero", c.estAbsente() && !d.estAbsente());
    verifier("zero reel n'est pas absent", !Devoir(1, 1, 0).estAbsente());

    bool refuse = false;
    try { Devoir x(1, 1, 2500); }
    catch (const std::invalid_argument&) { refuse = true; }
    verifier("note 25 refusee", refuse);

    std::cout << reussis << " sur "<<  total <<  " : "
              <<(reussis == total ? "la logique est juste." : "il y a des echecs.") <<"\n";
    return reussis == total ? 0 : 1;
}
