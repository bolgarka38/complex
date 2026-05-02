#include "complex.hpp"
#include <cmath>


Complex::Complex() : re(0.0), im(0.0) {}

Complex::Complex(double r) : re(r), im(0.0) {}

Complex::Complex(double r, double i) : re(r), im(i) {}

Complex Complex::FromPolar(double r, double phi) {
    return Complex(r * std::cos(phi), r * std::sin(phi));
}


double Complex::GetRe() const {
    return re;
}

double Complex::GetIm() const {
    return im;
}


Complex Complex::Conj() const {
    return Complex(re, -im);
}

double Complex::Abs() const {
    return std::sqrt(re * re + im * im);
}

double Complex::Arg() const {
    return std::atan2(im, re);
}


Complex& Complex::operator+=(const Complex& other) {
    re += other.re;
    im += other.im;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    re -= other.re;
    im -= other.im;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    double new_re = re * other.re - im * other.im;
    double new_im = re * other.im + im * other.re;
    re = new_re;
    im = new_im;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double denom = other.re * other.re + other.im * other.im;
    double new_re = (re * other.re + im * other.im) / denom;
    double new_im = (im * other.re - re * other.im) / denom;
    re = new_re;
    im = new_im;
    return *this;
}


Complex& Complex::operator+=(double d) {
    re += d;
    return *this;
}

Complex& Complex::operator-=(double d) {
    re -= d;
    return *this;
}

Complex& Complex::operator*=(double d) {
    re *= d;
    im *= d;
    return *this;
}

Complex& Complex::operator/=(double d) {
    re /= d;
    im /= d;
    return *this;
}


Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-re, -im);
}


Complex operator+(const Complex& lhs, const Complex& rhs) {
    Complex result = lhs;
    result += rhs;
    return result;
}

Complex operator+(const Complex& lhs, double rhs) {
    return lhs + Complex(rhs);
}

Complex operator+(double lhs, const Complex& rhs) {
    return Complex(lhs) + rhs;
}

Complex operator-(const Complex& lhs, const Complex& rhs) {
    Complex result = lhs;
    result -= rhs;
    return result;
}

Complex operator-(const Complex& lhs, double rhs) {
    return lhs - Complex(rhs);
}

Complex operator-(double lhs, const Complex& rhs) {
    return Complex(lhs) - rhs;
}

Complex operator*(const Complex& lhs, const Complex& rhs) {
    Complex result = lhs;
    result *= rhs;
    return result;
}

Complex operator*(const Complex& lhs, double rhs) {
    return lhs * Complex(rhs);
}

Complex operator*(double lhs, const Complex& rhs) {
    return Complex(lhs) * rhs;
}

Complex operator/(const Complex& lhs, const Complex& rhs) {
    Complex result = lhs;
    result /= rhs;
    return result;
}

Complex operator/(const Complex& lhs, double rhs) {
    return lhs / Complex(rhs);
}

Complex operator/(double lhs, const Complex& rhs) {
    return Complex(lhs) / rhs;
}


std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.re << ", " << c.im;
    return os;
}

std::istream& operator>>(std::istream& is, Complex& c) {
    is >> c.re >> c.im;
    return is;
}
