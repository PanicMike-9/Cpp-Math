#pragma once

#include "fmathx.hpp"
#include <print>

inline float test_scalar_cbrt(float a)
{
    if (a == 0.0f)
        return 0.0f;

    const bool negative {a < 0.0f};
    const float target {negative ? -a : a};

    float y {target > 1.0f ? (target / 3.0f) : 1.0f};

#if 0
    // 12 iteration approach, works for smaller cube roots
    for (int i {}; i < 12; ++i)
    {
        y = (2.0f * y + target / (y * y)) / 3.0f;
    }
#endif

    while (true)
    {
        float next {(2.0f * y + target / (y * y)) / 3.0f};
        
        // using relative tolerance, checking how big the change is in percentage
        if (std::abs(next - y) <= 1e-6f * next)
        {
            y = next;
            break;
        }

        y = next;
    }

    return negative ? -y : y;
}

inline void test_128_min_max()
{
    __m128 val1 {_mm_setr_ps(1.0, 7.0f, 9.0f, 16.0f)};
    __m128 val2 {_mm_setr_ps(2.0, 5.0f, 10.0f, 14.0f)};

    __m128 res_min {fmx::min_128(val1, val2)};

    alignas(16) float out_min[4];
    _mm_store_ps(out_min, res_min);

    std::print("128-bit Min values: ");
    for (int i {}; i < 4; ++i)
    {
        std::print("{} ", out_min[i]);
    }
    std::println();

    __m128 res_max {fmx::max_128(val1, val2)};

    alignas(16) float out_max[4];
    _mm_store_ps(out_max, res_max);

    std::print("128-bit Max values: ");
    for (int i {}; i < 4; ++i)
    {
        std::print("{} ", out_max[i]);
    }
    std::println();
}

inline void test_256_min_max()
{
    __m256 val1 {_mm256_setr_ps(1.0, 7.0f, 9.0f, 16.0f, 8.0f, 99.0f, 44.1f, 52.9f)};
    __m256 val2 {_mm256_setr_ps(2.0, 5.0f, 10.0f, 14.0f, 6.0f, 101.2f, 29.9f, 52.8f)};

    __m256 res_min {fmx::min_256(val1, val2)};

    alignas(32) float out_min[8];
    _mm256_store_ps(out_min, res_min);

    std::print("256-bit Min values: ");
    for (int i {}; i < 8; ++i)
    {
        std::print("{} ", out_min[i]);
    }
    std::println();

    __m256 res_max {fmx::max_256(val1, val2)};

    alignas(32) float out_max[8];
    _mm256_store_ps(out_max, res_max);

    std::print("256-bit Max values: ");
    for (int i {}; i < 8; ++i)
    {
        std::print("{} ", out_max[i]);
    }
    std::println();
}

inline void test_128_sqrt()
{
    __m128 input {_mm_setr_ps(1.0f, 4.0f, 9.0f, 16.0f)};
    __m128 result {fmx::sqrt_128(input)};

    alignas(16) float output[4];
    _mm_store_ps(output, result);

    for (int i {}; i < 4; ++i)
    {
        std::print("{} ", output[i]);
    }
    std::println();
}

inline void test_256_sqrt()
{
    __m256 input {_mm256_setr_ps(1.0f, 4.0f, 9.0f, 16.0f, 1.0f, 4.0f, 9.0f, 16.0f)};
    __m256 result {fmx::sqrt_256(input)};

    alignas(32) float output[8];
    _mm256_store_ps(output, result);

    for (int i {}; i < 8; ++i)
    {
        std::print("{} ", output[i]);
    }
    std::println();
}

inline void test_128f_vec_dot()
{
    alignas(16) constexpr float a[4] {8.0f, 16.0f, 32.0f, 40.0f};
    alignas(16) constexpr float b[4] {19.0f, 27.0f, 43.0f, 51.0f};

    alignas(16) float result {fmx::vector_dot_floats_128(a, b)};
    
    std::println("{} ", result);
}

inline void test_256f_addition()
{
    alignas(32) constexpr float a[8] {8.0f, 16.0f, 32.0f, 40.0f, 48.0f, 56.0f, 64.0f, 72.0f};
    alignas(32) constexpr float b[8] {19.0f, 27.0f, 43.0f, 51.0f, 59.0f, 67.0f, 75.0f, 83.0f};
    alignas(32) float result[8];

    fmx::add_floats_256(a, b, result);

    for (const float i : result)
    {
        std::print("{} ", i);
    }
    std::println();
}

inline void test_256f_scalar_multiplication()
{
    alignas(32) float a[8] {8.0f, 16.0f, 32.0f, 40.0f, 48.0f, 56.0f, 64.0f, 72.0f};
    alignas(32) float b[8] {19.0f, 27.0f, 43.0f, 51.0f, 59.0f, 67.0f, 75.0f, 83.0f};
    const float scalar {100.0f};

    // causes core dumped, stack smashing error with GCC when array size is not known at compile time, no issues with Clang
    fmx::array_multiply_scalar_256(a, 8, scalar);

    for (const float i : a)
    {
        std::print("{} ", i);
    }
    std::println();

    fmx::array_multiply_scalar_256(b, 8, scalar);

    for (const float i : b)
    {
        std::print("{} ", i);
    }
    std::println();
}

inline void test_256f_multiplication()
{
    // alignas 32 = 8 floats * 4 
    alignas(32) float a[8] {8.0f, 16.0f, 32.0f, 40.0f, 48.0f, 56.0f, 64.0f, 72.0f};
    alignas(32) float b[8] {8.0f, 16.0f, 32.0f, 40.0f, 48.0f, 56.0f, 64.0f, 72.0f};
    alignas(32) float result[8];

    fmx::multiply_floats_256(a, b, result);

    for (const float i : result)
    {
        std::print("{} ", i);
    }
    std::println();
}

inline void test_128f_addition()
{
    alignas(16) float a[4] {88.0f, 1600.0f, 44.0f, 4000.49f};
    alignas(16) float b[4] {7.0f, 14.0f, 302.0f, 21.98f};
    alignas(16) float result[4];
    fmx::add_floats_128(a, b, result);

    for (const float i : result)
    {
        std::print("{} ", i);
    }
    std::println();
}

inline void test_128f_multiplication()
{
    // alignas 16 = 4 floats * 4 
    alignas(16) float a[4] {8.0f, 16.0f, 32.0f, 40.0f};
    alignas(16) float b[4] {8.0f, 16.0f, 32.0f, 40.0f};
    alignas(16) float result[4];

    fmx::multiply_floats_128(a, b, result);

    for (const float i : result)
    {
        std::print("{} ", i);
    }
    std::println();
}

[[gnu::always_inline]] inline bool supports_avx2()
{
#if defined(__GNUC__) || defined(__clang__)
    __builtin_cpu_init();
    return __builtin_cpu_supports("avx2");
#else
    return false;
#endif
}

#if 0
#include <fmt/core.h>
#include <fmt/color.h>

// inline void cpu_feature_check(); // Warning: Requires fmt/core.h & fmt/color.h
[[gnu::always_inline]] inline void cpu_feature_check() 
{
#if defined(__GNUC__) || defined(__clang__)
    __builtin_cpu_init();

    fmt::print(fg(fmt::color::green), "=== Hardware fmx Support ===\n");
    fmt::print(fg(fmt::color::green), "SSE4.1:  {}\n", __builtin_cpu_supports("sse4.1"));
    fmt::print(fg(fmt::color::green), "SSE4.2:  {}\n", __builtin_cpu_supports("sse4.2"));
    fmt::print(fg(fmt::color::green), "AVX:     {}\n", __builtin_cpu_supports("avx"));
    fmt::print(fg(fmt::color::green), "AVX2:    {}\n", __builtin_cpu_supports("avx2"));
    fmt::print(fg(fmt::color::green), "AVX512F: {}\n", __builtin_cpu_supports("avx512f"));

#else 
    fmt::print(fg(fmt::color::red), "\n!!! Non-GCC/Clang compiler detected (fmx check skipped) !!!\n");
#endif
}
#endif
