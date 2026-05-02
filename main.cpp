#include <iostream>
#include "test.hpp"
#include "complex.hpp"

int main() {
    setlocale(LC_ALL, "Russian");
    std::cout << "Запуск автотестов для класса Complex...\n";

    test_constructors();
    test_from_polar();
    test_conj();
    test_abs();
    test_arg();
    test_compound_assign_complex();
    test_compound_assign_double();
    test_binary_operators();
    test_unary_operators();
    test_io_operators();
    test_const_methods();

    std::cout << "Все тесты успешно пройдены!\n";
    return 0;
}
