#ifndef COMPLEX_HPP_INCLUDED
#define COMPLEX_HPP_INCLUDED

#include <iostream>


class Complex {
private:
    double re;
    double im;

public:
    Complex();
    Complex(double r);
    Complex(double r, double i);

    static Complex FromPolar(double r, double phi);

    double GetRe() const;
    double GetIm() const;

    Complex Conj() const;
    double Abs() const;
    double Arg() const;

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    Complex& operator+=(double d);
    Complex& operator-=(double d);
    Complex& operator*=(double d);
    Complex& operator/=(double d);

    Complex operator+() const;
    Complex operator-() const;

    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
    friend std::istream& operator>>(std::istream& is, Complex& c);
};


Complex operator+(const Complex& lhs, const Complex& rhs);
Complex operator+(const Complex& lhs, double rhs);
Complex operator+(double lhs, const Complex& rhs);

Complex operator-(const Complex& lhs, const Complex& rhs);
Complex operator-(const Complex& lhs, double rhs);
Complex operator-(double lhs, const Complex& rhs);

Complex operator*(const Complex& lhs, const Complex& rhs);
Complex operator*(const Complex& lhs, double rhs);
Complex operator*(double lhs, const Complex& rhs);

Complex operator/(const Complex& lhs, const Complex& rhs);
Complex operator/(const Complex& lhs, double rhs);
Complex operator/(double lhs, const Complex& rhs);

#endif // COMPLEX_HPP_INCLUDED
