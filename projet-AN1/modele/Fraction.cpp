#include"Fraction.h"
#include <numeric>
#include<stdexcept>
#include<cstdlib>
Fraction::Fraction(long long num , long long dem) : num_(num) , dem_(dem) {
    if(dem_ == 0){
        throw std:: invalid_argument("denominateur nul") ;
            }
        if(dem_ <0){
            num_ = -num_ ;
            dem_ = -dem_ ;

    }
    simplifier();
}
void Fraction::simplifier(){
    long long g = std::gcd(num_ , dem_);
    if(g > 1){
        num_ /= g ;
        dem_ /=g ;
    }
}
Fraction Fraction::operator+(const Fraction& autre) const {
    return Fraction(num_ * autre.dem_ + autre.num_ * dem_ , dem_ * autre.dem_);
}
Fraction Fraction::operator*(const Fraction& autre) const{
    return Fraction(num_* autre.num_ , dem_ * autre.dem_ ) ;
}
Fraction Fraction::operator/(const Fraction& autre) const{
    if(autre.num_ == 0){
        throw std:: invalid_argument("division par zero") ;
    }
    return Fraction(num_ * autre.dem_ , dem_ * autre.num_) ;
}
bool Fraction::operator==(const Fraction& autre) const{
    return num_ == autre.num_ && dem_ == autre.dem_ ; 
}
bool Fraction::operator<(const Fraction& autre) const{
    return num_ * autre.dem_ < autre.num_ * dem_ ;
}
long long Fraction::  arrondiCentieme() const {
    long long haut = 2 * num_ * 100 + dem_ ;
    long long bas = 2 * dem_ ;
    long long q = haut / bas ;
    if(haut % bas != 0 && haut < 0 ){
        --q ;
    }
    return q ;
}
std::string Fraction:: enTexte() const {
    long long c = arrondiCentieme();
    std::string signe = (c< 0) ? "-":"";
    long long a = std::llabs(c) ;
    long long entier = a / 100 ;
    long long reste = a % 100 ;
    std ::string dec =(reste < 10 ? "0": "") + std::to_string(reste);
    return signe + std::to_string(entier) + "," + dec ;
}








