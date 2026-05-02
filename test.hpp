#ifndef TEST_HPP_INCLUDED
#define TEST_HPP_INCLUDED

    void check_eq(double expected, double actual, const char* expr, const char* file, int line);
    void check_double_eq(double expected, double actual, double eps, const char* expr, const char* file, int line);
    void fail(const char* file, int line, const std::string& msg);

    void test_constructors();
    void test_from_polar();
    void test_conj();
    void test_abs();
    void test_arg();
    void test_compound_assign_complex();
    void test_compound_assign_double();
    void test_binary_operators();
    void test_unary_operators();
    void test_io_operators();
    void test_const_methods();

#endif // TEST_HPP_INCLUDED
