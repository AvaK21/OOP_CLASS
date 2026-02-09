//Ava Kirkland - OOP Rational Project
#include "rational.hpp"
#include <iostream>

//Constructors
Rational::Rational(long numerator, long denominator) :
	numerator(numerator), denominator(denominator) {

	Reduce();
}

//Convertert Operators  convert a double to a rational, int, double,

Rational::Rational(double d) {
	numerator = (long)(d * doubleBase);
	denominator = doubleBase;
	Reduce();
}

Rational::operator double() const {
	return((double)numerator / (double)denominator);
}

Rational::operator int() const {
	return((int)numerator / (int)denominator);
}

//Get and Setters

long Rational::num() const {
	return numerator;
}
long Rational::den() const {
	return denominator;
}

void Rational::den(long denominator){
	if (denominator == 0) {
		throw std::domain_error("Can't have the denominator be set to 0");
	}
	this->denominator = denominator;
	Reduce();
}

void Rational::num(long numerator) {
	this->numerator = numerator;
	Reduce();
}

//Math unary-, binary +,-,*,/

Rational Rational::operator-()const {
	Rational result = { -numerator,denominator };
	return result;
}

Rational operator+(const Rational& lValue, const Rational& rValue) {
	long lcm = Rational::LeastCommonMultiple(lValue.den(), rValue.den());
	long n = lValue.num() * (lcm / lValue.den()) + rValue.num() * (lcm / rValue.den());
	long d = lcm;
	Rational result{ n,d };  
	return result;
}

Rational operator-(const Rational& lValue, const Rational& rValue) {
	long lcm = Rational::LeastCommonMultiple(lValue.den(), rValue.den());
	long n = lValue.num() * (lcm / lValue.den()) - rValue.num() * (lcm / rValue.den());
	long d = lcm;
	Rational result{ n,d }; 
	return result;
}

Rational operator*(const Rational& lValue, const Rational& rValue) {
	
	long n = lValue.num() * rValue.num();
	long d = lValue.den() * rValue.den();
	Rational result = { n,d };
	return result;
}

Rational operator/(const Rational& lValue, const Rational& rValue){

	if (rValue.num() == 0) {
		throw std::domain_error("Can't divide by zero. We don't want to break math.");
	}
	long n = (lValue.num() * rValue.den());
	long d = (lValue.den() * rValue.num());
	Rational result = { n,d };
	return result;
}

//Math Assignment operators  +=, -=,*=, /= , pre and post ++, --

Rational Rational::operator+=(const Rational& rValue) {
	Rational result = *this + rValue;
	*this = result;
	Reduce();
	return *this;
}


Rational Rational::operator-=(const Rational& rValue){
	Rational result = *this - rValue;
	*this = result;
	Reduce();
	return *this;
}

Rational Rational::operator*=(const Rational& rValue){
	Rational result = *this * rValue;
	*this = result;
	Reduce();
	return *this;
}

Rational Rational::operator/=(const Rational& rValue){
	Rational result = *this / rValue;
	*this = result;
	Reduce();
	return *this;
}

Rational Rational::operator++(){
	Rational result = *this + 1;
	*this = result;
	Reduce();
	return *this;
}

Rational Rational::operator++(int garbage){
	Rational result = *this;
	*this = result + 1;
	Reduce();
	return result;
}

Rational Rational::operator--(){
	Rational result = *this - 1;
	*this = result;
	Reduce();
	return *this;
}

Rational Rational::operator--(int garbage){
	Rational result = *this;
	*this = result - 1;
	Reduce();
	return result;
}

//Compare Operators ==, !=, <, >, <=, >=

bool operator==(const Rational& lValue, const Rational& rValue) {
	bool result = (lValue.num() == rValue.num() && lValue.den() == rValue.den());
	return result;
}

bool operator!=(const Rational& lValue, const Rational& rValue) {
	bool result = ((lValue.num() != rValue.num()) || (lValue.den() != rValue.den()));
	return result;
}

bool operator<(const Rational& lValue, const Rational& rValue) {
	bool result = ((double)lValue < (double)rValue);
	return result;
}

bool operator>(const Rational& lValue, const Rational& rValue) {
	bool result = ((double)lValue > (double)rValue);
	return result;
}

bool operator<=(const Rational& lValue, const Rational& rValue) {
	bool result = ((lValue == rValue) || (lValue < rValue));
	return result;
}

bool operator>=(const Rational& lValue, const Rational& rValue) {
	bool result = ((lValue == rValue) || (lValue > rValue));
	return result;
}

 //Stream operators  << and >>

std::ostream& operator<<(std::ostream& out, const Rational& rValue) {
	out << rValue.num() << '/' << rValue.den();
	return out;
}


std::istream& operator>>(std::istream& in, Rational& rValue) {
	long n;
	char a;
	long d;

	in >> n;
	in >> a;
	in >> d;
	rValue = { n,d };
	return in;

}



long Rational::LeastCommonMultiple(long x, long y) 
{
	long result = x;

	while (result % y != 0)
	{
		result += x;
	}

	return result;
}
long Rational::GreatestCommonDivisor(long x, long y) 
{
	long remainder = x % y;

	while (remainder != 0)
	{
		x = y;
		y = remainder;
		remainder = x % y;
	}

	return y;
}

void Rational::Reduce()
{
	if (denominator == 0) {
		throw std::domain_error("Can't have the denominator be set to 0");
	}
	long GCD = GreatestCommonDivisor(numerator, denominator);
	
	numerator = numerator / GCD;
	denominator = denominator / GCD;
	if (numerator == 0) {
		denominator = 1;
	}
	else if (denominator < 0) {
		denominator = -denominator;
		numerator = -numerator;
	}

}
