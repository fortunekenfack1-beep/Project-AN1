#pragma once
#include<string>
class Fraction{
    public : 
    Fraction(long long num = 0 , long long dem = 1);
    long long num() const {  return num_;  }
    long long dem() const { return dem_ ;}
    Fraction operator+(const Fraction& autre) const ;    
    Fraction operator*(const Fraction& autre) const ;
    Fraction operator/(const Fraction& autre) const ;
    bool operator==(const Fraction& autre) const ;
    bool operator<(const Fraction& autre) const ; 
    long long arrondiCentieme() const ;
    std::string enTexte() const;
    private :
    long long num_ ;
    long long dem_ ;
    void simplifier();
};
