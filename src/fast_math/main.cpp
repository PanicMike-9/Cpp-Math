#include <print>
#include "test_fmathx.hpp"

int main()
{
#if 1
    std::println("128-bit float addition");
    test_128f_addition();

    std::println("256-bit addition");
    test_256f_addition();

    std::println("256-bit float multiplication");
    test_256f_multiplication();          

    std::println("128-bit float multiplication");
    test_128f_multiplication();

    std::println("256-bit float scalar multiplication");
    test_256f_scalar_multiplication();

    std::println("256-bit float vec dot product");
    test_128f_vec_dot();

    test_128_sqrt();
    test_256_sqrt();

    test_128_min_max();
    test_256_min_max();
#endif

    std::println("cbrt of 144: {}", test_scalar_cbrt(144.0f));
}
