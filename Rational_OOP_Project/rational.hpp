//Ava Kirkland - OOP Rational Project
#pragma once
#include<iostream>

class Rational
{
public:
	Rational(long numerator = 0, long denoinator =1);
	explicit Rational(double d);
	long num() const;
	long den() const;
	void den(long denominator);
	void num(long numerator);

	Rational operator-()const;

	explicit operator double() const;
	explicit operator int() const;

	Rational operator+=(const Rational& rValue);
	Rational operator-=(const Rational& rValue);
	Rational operator*=(const Rational& rValue);
	Rational operator/=(const Rational& rValue);

	Rational operator++();
	Rational operator++(int garbage);
	Rational operator--();
	Rational operator--(int garbage);

	static long LeastCommonMultiple(long x, long y);
	static long GreatestCommonDivisor(long x, long y);
	void Reduce();

private:
	long numerator;
	long denominator;
	static  const long doubleBase = 1000000;
};

Rational operator+(const Rational& lValue, const Rational& rValue);
Rational operator-(const Rational& lValue, const Rational& rValue);
Rational operator*(const Rational& lValue, const Rational& rValue);
Rational operator/(const Rational& lValue, const Rational& rValue);

bool operator==(const Rational& lValue, const Rational& rValue);
bool operator!=(const Rational& lValue, const Rational& rValue);
bool operator>(const Rational& lValue, const Rational& rValue);
bool operator<(const Rational& lValue, const Rational& rValue);
bool operator>=(const Rational& lValue, const Rational& rValue);
bool operator<=(const Rational& lValue, const Rational& rValue);

 std::ostream& operator<<(std::ostream& out, const Rational& rValue);
 std::istream& operator>>(std::istream& in, Rational& rValue);