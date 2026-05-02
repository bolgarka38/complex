#include "complex.hpp"
#include "test.hpp"
#include <iostream>
#include <sstream>
#include <cmath>
#include <cstdlib>

void fail(const char* file, int line, const std::string& msg) {
    std::cerr << file << ":" << line << " : ОШИБКА: " << msg << std::endl;
    std::exit(1);
}

void check_eq(double expected, double actual, const char* expr, const char* file, int line, const std::string& context) {
    if (expected != actual) {
        std::ostringstream oss;
        oss << context << " | Проверка: " << expr
            << " | Ожидалось: " << expected << " | Получено: " << actual;
        fail(file, line, oss.str());
    } else {
        std::cout << "[OK] " << context << " | " << expr
                  << " = " << actual << " (ожидалось " << expected << ")" << std::endl;
    }
}

void check_double_eq(double expected, double actual, double eps, const char* expr, const char* file, int line, const std::string& context) {
    if (std::fabs(expected - actual) > eps) {
        std::ostringstream oss;
        oss << context << " | Проверка: " << expr
            << " | Ожидалось: " << expected << " | Получено: " << actual
            << " | Разница: " << std::fabs(expected - actual) << " > " << eps;
        fail(file, line, oss.str());
    } else {
        std::cout << "[OK] " << context << " | " << expr
                  << " = " << actual << " (ожидалось ~" << expected << ", eps=" << eps << ")" << std::endl;
    }
}

void check_condition(bool cond, const char* cond_str, const char* file, int line, const std::string& context) {
    if (!cond) {
        std::ostringstream oss;
        oss << context << " | Условие не выполнено: " << cond_str;
        fail(file, line, oss.str());
    } else {
        std::cout << "[OK] " << context << " | Условие: " << cond_str << " истинно" << std::endl;
    }
}


void test_constructors() {
    std::cout << "\nТест конструкторов:" << std::endl;

    Complex c1;
    check_eq(0.0, c1.GetRe(), "c1.GetRe()", __FILE__, __LINE__, "Конструктор по умолчанию: re");
    check_eq(0.0, c1.GetIm(), "c1.GetIm()", __FILE__, __LINE__, "Конструктор по умолчанию: im");

    Complex c2(3.5);
    check_eq(3.5, c2.GetRe(), "c2.GetRe()", __FILE__, __LINE__, "Конструктор от double(3.5): re");
    check_eq(0.0, c2.GetIm(), "c2.GetIm()", __FILE__, __LINE__, "Конструктор от double(3.5): im");

    Complex c3(1.0, 2.0);
    check_eq(1.0, c3.GetRe(), "c3.GetRe()", __FILE__, __LINE__, "Конструктор (1.0,2.0): re");
    check_eq(2.0, c3.GetIm(), "c3.GetIm()", __FILE__, __LINE__, "Конструктор (1.0,2.0): im");
}

void test_from_polar() {
    std::cout << "\nТест FromPolar" << std::endl;
    const double eps = 1e-12;
    const double pi = std::acos(-1.0);
    double r, phi;
    Complex c;

    r = 1.0; phi = 0.0;
    c = Complex::FromPolar(r, phi);
    std::cout << "Вход: r=" << r << ", phi=" << phi << " (полярные координаты)" << std::endl;
    check_double_eq(1.0, c.GetRe(), eps, "c.GetRe()", __FILE__, __LINE__, "FromPolar(1,0): re");
    check_double_eq(0.0, c.GetIm(), eps, "c.GetIm()", __FILE__, __LINE__, "FromPolar(1,0): im");

    r = 2.0; phi = pi / 2;
    c = Complex::FromPolar(r, phi);
    std::cout << "Вход: r=" << r << ", phi=" << phi << std::endl;
    check_double_eq(0.0, c.GetRe(), eps, "c.GetRe()", __FILE__, __LINE__, "FromPolar(2,pi/2): re");
    check_double_eq(2.0, c.GetIm(), eps, "c.GetIm()", __FILE__, __LINE__, "FromPolar(2,pi/2): im");

    r = std::sqrt(2.0); phi = pi / 4;
    c = Complex::FromPolar(r, phi);
    std::cout << "Вход: r=" << r << ", phi=" << phi << std::endl;
    check_double_eq(1.0, c.GetRe(), eps, "c.GetRe()", __FILE__, __LINE__, "FromPolar(sqrt2,pi/4): re");
    check_double_eq(1.0, c.GetIm(), eps, "c.GetIm()", __FILE__, __LINE__, "FromPolar(sqrt2,pi/4): im");
}

void test_conj() {
    std::cout << "\nТест Conj" << std::endl;
    Complex c(3.0, 4.0);
    std::cout << "Исходное комплексное число: " << c.GetRe() << " + " << c.GetIm() << "i" << std::endl;
    Complex conj = c.Conj();
    check_eq(3.0, conj.GetRe(), "conj.GetRe()", __FILE__, __LINE__, "Сопряжённое: re");
    check_eq(-4.0, conj.GetIm(), "conj.GetIm()", __FILE__, __LINE__, "Сопряжённое: im");
}

void test_abs() {
    std::cout << "\nТест Abs" << std::endl;
    const double eps = 1e-12;
    Complex c1(3.0, 4.0);
    std::cout << "Число: " << c1.GetRe() << " + " << c1.GetIm() << "i" << std::endl;
    check_double_eq(5.0, c1.Abs(), eps, "c1.Abs()", __FILE__, __LINE__, "Модуль (3,4)");

    Complex c2(0.0, 0.0);
    std::cout << "Число: (0,0)" << std::endl;
    check_double_eq(0.0, c2.Abs(), eps, "c2.Abs()", __FILE__, __LINE__, "Модуль (0,0)");

    Complex c3(-5.0, 0.0);
    std::cout << "Число: (-5,0)" << std::endl;
    check_double_eq(5.0, c3.Abs(), eps, "c3.Abs()", __FILE__, __LINE__, "Модуль (-5,0)");
}

void test_arg() {
    std::cout << "\nТест Arg" << std::endl;
    const double eps = 1e-12;
    const double pi = std::acos(-1.0);
    Complex c;

    c = Complex(1.0, 0.0);
    std::cout << "Число: (1,0)" << std::endl;
    check_double_eq(0.0, c.Arg(), eps, "c.Arg()", __FILE__, __LINE__, "Аргумент (1,0)");

    c = Complex(0.0, 1.0);
    std::cout << "Число: (0,1)" << std::endl;
    check_double_eq(pi/2, c.Arg(), eps, "c.Arg()", __FILE__, __LINE__, "Аргумент (0,1)");

    c = Complex(0.0, -1.0);
    std::cout << "Число: (0,-1)" << std::endl;
    check_double_eq(-pi/2, c.Arg(), eps, "c.Arg()", __FILE__, __LINE__, "Аргумент (0,-1)");

    c = Complex(1.0, 1.0);
    std::cout << "Число: (1,1)" << std::endl;
    check_double_eq(pi/4, c.Arg(), eps, "c.Arg()", __FILE__, __LINE__, "Аргумент (1,1)");

    c = Complex(0.0, 0.0);
    std::cout << "Число: (0,0)" << std::endl;
    check_double_eq(0.0, c.Arg(), eps, "c.Arg()", __FILE__, __LINE__, "Аргумент (0,0)");
}

void test_compound_assign_complex() {
    std::cout << "\nТест составных операторов с complex" << std::endl;
    const double eps = 1e-12;
    Complex a, b;

    a = Complex(1,2); b = Complex(3,4);
    std::cout << "a = (1,2), b = (3,4), выполняем a += b" << std::endl;
    a += b;
    check_eq(4.0, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a += b : re");
    check_eq(6.0, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a += b : im");

    a = Complex(1,2); b = Complex(3,4);
    std::cout << "a = (1,2), b = (3,4), выполняем a -= b" << std::endl;
    a -= b;
    check_eq(-2.0, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a -= b : re");
    check_eq(-2.0, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a -= b : im");

    a = Complex(1,2); b = Complex(3,4);
    std::cout << "a = (1,2), b = (3,4), выполняем a *= b" << std::endl;
    a *= b;
    check_eq(-5.0, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a *= b : re");
    check_eq(10.0, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a *= b : im");

    a = Complex(1,2); b = Complex(3,4);
    std::cout << "a = (1,2), b = (3,4), выполняем a /= b" << std::endl;
    a /= b;
    check_double_eq(0.44, a.GetRe(), eps, "a.GetRe()", __FILE__, __LINE__, "a /= b : re");
    check_double_eq(0.08, a.GetIm(), eps, "a.GetIm()", __FILE__, __LINE__, "a /= b : im");
}

void test_compound_assign_double() {
    std::cout << "\nТест составных операторов с double" << std::endl;
    Complex a;

    a = Complex(1,2);
    std::cout << "a = (1,2), выполняем a += 5.0" << std::endl;
    a += 5.0;
    check_eq(6.0, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a += 5 : re");
    check_eq(2.0, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a += 5 : im");

    a = Complex(1,2);
    std::cout << "a = (1,2), выполняем a -= 5.0" << std::endl;
    a -= 5.0;
    check_eq(-4.0, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a -= 5 : re");
    check_eq(2.0, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a -= 5 : im");

    a = Complex(1,2);
    std::cout << "a = (1,2), выполняем a *= 5.0" << std::endl;
    a *= 5.0;
    check_eq(5.0, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a *= 5 : re");
    check_eq(10.0, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a *= 5 : im");

    a = Complex(1,2);
    std::cout << "a = (1,2), выполняем a /= 5.0" << std::endl;
    a /= 5.0;
    check_eq(0.2, a.GetRe(), "a.GetRe()", __FILE__, __LINE__, "a /= 5 : re");
    check_eq(0.4, a.GetIm(), "a.GetIm()", __FILE__, __LINE__, "a /= 5 : im");
}

void test_binary_operators() {
    std::cout << "\nТест бинарных операторов" << std::endl;
    const double eps = 1e-12;
    Complex a(1,2), b(3,4);

    std::cout << "a = (1,2), b = (3,4)" << std::endl;

    Complex sum = a + b;
    std::cout << "a + b = ";
    check_eq(4.0, sum.GetRe(), "sum.GetRe()", __FILE__, __LINE__, "a+b : re");
    check_eq(6.0, sum.GetIm(), "sum.GetIm()", __FILE__, __LINE__, "a+b : im");

    Complex sum_cd = a + 5.0;
    std::cout << "a + 5 = ";
    check_eq(6.0, sum_cd.GetRe(), "sum_cd.GetRe()", __FILE__, __LINE__, "a+5 : re");
    check_eq(2.0, sum_cd.GetIm(), "sum_cd.GetIm()", __FILE__, __LINE__, "a+5 : im");

    Complex sum_dc = 5.0 + a;
    std::cout << "5 + a = ";
    check_eq(6.0, sum_dc.GetRe(), "sum_dc.GetRe()", __FILE__, __LINE__, "5+a : re");
    check_eq(2.0, sum_dc.GetIm(), "sum_dc.GetIm()", __FILE__, __LINE__, "5+a : im");

    Complex diff = a - b;
    std::cout << "a - b = ";
    check_eq(-2.0, diff.GetRe(), "diff.GetRe()", __FILE__, __LINE__, "a-b : re");
    check_eq(-2.0, diff.GetIm(), "diff.GetIm()", __FILE__, __LINE__, "a-b : im");

    Complex diff_cd = a - 5.0;
    std::cout << "a - 5 = ";
    check_eq(-4.0, diff_cd.GetRe(), "diff_cd.GetRe()", __FILE__, __LINE__, "a-5 : re");
    check_eq(2.0, diff_cd.GetIm(), "diff_cd.GetIm()", __FILE__, __LINE__, "a-5 : im");

    Complex diff_dc = 5.0 - a;
    std::cout << "5 - a = ";
    check_eq(4.0, diff_dc.GetRe(), "diff_dc.GetRe()", __FILE__, __LINE__, "5-a : re");
    check_eq(-2.0, diff_dc.GetIm(), "diff_dc.GetIm()", __FILE__, __LINE__, "5-a : im");

    Complex prod = a * b;
    std::cout << "a * b = ";
    check_eq(-5.0, prod.GetRe(), "prod.GetRe()", __FILE__, __LINE__, "a*b : re");
    check_eq(10.0, prod.GetIm(), "prod.GetIm()", __FILE__, __LINE__, "a*b : im");

    Complex prod_cd = a * 5.0;
    std::cout << "a * 5 = ";
    check_eq(5.0, prod_cd.GetRe(), "prod_cd.GetRe()", __FILE__, __LINE__, "a*5 : re");
    check_eq(10.0, prod_cd.GetIm(), "prod_cd.GetIm()", __FILE__, __LINE__, "a*5 : im");

    Complex prod_dc = 5.0 * a;
    std::cout << "5 * a = ";
    check_eq(5.0, prod_dc.GetRe(), "prod_dc.GetRe()", __FILE__, __LINE__, "5*a : re");
    check_eq(10.0, prod_dc.GetIm(), "prod_dc.GetIm()", __FILE__, __LINE__, "5*a : im");

    Complex quot = a / b;
    std::cout << "a / b = ";
    check_double_eq(0.44, quot.GetRe(), eps, "quot.GetRe()", __FILE__, __LINE__, "a/b : re");
    check_double_eq(0.08, quot.GetIm(), eps, "quot.GetIm()", __FILE__, __LINE__, "a/b : im");

    Complex quot_cd = a / 5.0;
    std::cout << "a / 5 = ";
    check_double_eq(0.2, quot_cd.GetRe(), eps, "quot_cd.GetRe()", __FILE__, __LINE__, "a/5 : re");
    check_double_eq(0.4, quot_cd.GetIm(), eps, "quot_cd.GetIm()", __FILE__, __LINE__, "a/5 : im");

    Complex quot_dc = 5.0 / a;
    std::cout << "5 / a = ";
    check_double_eq(1.0, quot_dc.GetRe(), eps, "quot_dc.GetRe()", __FILE__, __LINE__, "5/a : re");
    check_double_eq(-2.0, quot_dc.GetIm(), eps, "quot_dc.GetIm()", __FILE__, __LINE__, "5/a : im");
}

void test_unary_operators() {
    std::cout << "\nТест унарных операторов" << std::endl;
    Complex a(1, -2);
    std::cout << "a = (1, -2)" << std::endl;

    Complex pos = +a;
    std::cout << "+a = ";
    check_eq(1.0, pos.GetRe(), "pos.GetRe()", __FILE__, __LINE__, "унарный + : re");
    check_eq(-2.0, pos.GetIm(), "pos.GetIm()", __FILE__, __LINE__, "унарный + : im");

    Complex neg = -a;
    std::cout << "-a = ";
    check_eq(-1.0, neg.GetRe(), "neg.GetRe()", __FILE__, __LINE__, "унарный - : re");
    check_eq(2.0, neg.GetIm(), "neg.GetIm()", __FILE__, __LINE__, "унарный - : im");
}

void test_io_operators() {
    std::cout << "\nТест операторов ввода/вывода" << std::endl;
    Complex c(3.5, -2.5);
    std::ostringstream oss;
    oss << c;
    std::string out_str = oss.str();
    std::cout << "Вывод комплексного (3.5,-2.5) через operator<<: \"" << out_str << "\"" << std::endl;
    check_condition(out_str == "3.5, -2.5", "out_str == \"3.5, -2.5\"", __FILE__, __LINE__, "operator<< формат");

    std::istringstream iss("4.2 6.7");
    Complex read;
    iss >> read;
    std::cout << "Ввод строки \"4.2 6.7\" через operator>>" << std::endl;
    std::cout << "Результат: re=" << read.GetRe() << ", im=" << read.GetIm() << std::endl;
    check_eq(4.2, read.GetRe(), "read.GetRe()", __FILE__, __LINE__, "operator>> : re");
    check_eq(6.7, read.GetIm(), "read.GetIm()", __FILE__, __LINE__, "operator>> : im");
}

void test_const_methods() {
    std::cout << "\nТест константных методов" << std::endl;
    const Complex c(5.0, -3.0);
    std::cout << "Константный объект (5, -3)" << std::endl;

    check_eq(5.0, c.GetRe(), "c.GetRe()", __FILE__, __LINE__, "const GetRe");
    check_eq(-3.0, c.GetIm(), "c.GetIm()", __FILE__, __LINE__, "const GetIm");

    Complex conj = c.Conj();
    std::cout << "Сопряжённое: ";
    check_eq(5.0, conj.GetRe(), "conj.GetRe()", __FILE__, __LINE__, "const Conj : re");
    check_eq(3.0, conj.GetIm(), "conj.GetIm()", __FILE__, __LINE__, "const Conj : im");

    const double eps = 1e-12;
    double abs_val = c.Abs();
    double expected_abs = std::sqrt(25.0+9.0);
    std::cout << "Модуль: ";
    check_double_eq(expected_abs, abs_val, eps, "c.Abs()", __FILE__, __LINE__, "const Abs");

    double arg_val = c.Arg();
    double expected_arg = std::atan2(-3.0, 5.0);
    std::cout << "Аргумент: ";
    check_double_eq(expected_arg, arg_val, eps, "c.Arg()", __FILE__, __LINE__, "const Arg");
}
