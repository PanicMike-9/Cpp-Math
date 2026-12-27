// Fast Math Extension(fmx/fmathx) an inline header only math library for AVX and AVX-2
#pragma once

// #include <xmmintrin.h> // maybe not required
#include <immintrin.h> // works for GCC, Clang and MSVC
#include <cassert>

namespace fmx
{

// ---- SSE 128-bit Functions ----
    
[[gnu::always_inline]] inline void multiply_floats_128(const float a[4], const float b[4], float result[4]) noexcept
{
    __m128 arr_a {_mm_loadu_ps(a)};
    __m128 arr_b {_mm_loadu_ps(b)};

    __m128 calculate {_mm_mul_ps(arr_a, arr_b)};
    _mm_storeu_ps(result, calculate);
}

[[gnu::always_inline]] inline void add_floats_128(const float a[4], const float b[4], float result[4]) noexcept
{
    __m128 arr_a {_mm_loadu_ps(a)};
    __m128 arr_b {_mm_loadu_ps(b)};

    __m128 calculate {_mm_add_ps(arr_a, arr_b)};
    _mm_storeu_ps(result, calculate);
}

[[gnu::always_inline]] inline void array_multiply_scalar_128(float* a, const std::size_t n, const float scalar) noexcept
{
    const __m128 arr_scalar {_mm_set1_ps(scalar)};
    std::size_t i {0};
    for (; i + 3 < n; i += 4)
    {
        __m128 arr_a = _mm_loadu_ps(&a[i]);
        __m128 calculate = _mm_mul_ps(arr_a, arr_scalar);
        _mm_storeu_ps(&a[i], calculate);
    }

    // process remainder values
    for (; i < n; ++i)
    {
        a[i] *= scalar;
    }
}

[[gnu::always_inline]] inline void array_add_scalar_128(float* a, const std::size_t n, const float scalar) noexcept
{
    const __m128 arr_scalar {_mm_set1_ps(scalar)};
    std::size_t i {0};
    for (; i + 3 < n; i += 4)
    {
        __m128 arr_a = _mm_loadu_ps(&a[i]);
        __m128 calculate = _mm_add_ps(arr_a, arr_scalar);
        _mm_storeu_ps(&a[i], calculate);
    }

    // process remainder values
    for (; i < n; ++i)
    {
        a[i] += scalar;
    }
}

[[gnu::always_inline]] inline float vector_dot_floats_128(const float a[4], const float b[4]) noexcept
{
    __m128 arr_a {_mm_loadu_ps(a)};
    __m128 arr_b {_mm_loadu_ps(b)};

    // _mm_dp_ps is not the best choice here, because of high latency (rewrite required)
    __m128 dot_product {_mm_dp_ps(arr_a, arr_b, 0xF1)}; 

    return _mm_cvtss_f32(dot_product);
}

[[gnu::always_inline]] inline __m128 min_128(__m128 a, __m128 b) noexcept
{
    return _mm_min_ps(a, b);
}

[[gnu::always_inline]] inline __m128 max_128(__m128 a, __m128 b) noexcept
{
    return _mm_max_ps(a, b);
}

[[gnu::always_inline]] inline __m128 clamp_128(__m128 value, __m128 min_val, __m128 max_val) noexcept
{
#ifndef NDEBUG

    __m128 cmp {_mm_cmple_ps(min_val, max_val)}; // _CMP_LE_OQ: comparison less than or equal ordered, quite
    // 0xF 4 1's or 0's
    assert(_mm_movemask_ps(cmp) == 0xF && "clamp_128: min_val must be <= max_val");

#endif

    return _mm_max_ps(min_val, _mm_min_ps(value, max_val));
}

[[gnu::always_inline]] inline __m128 sqrt_128(__m128 value) noexcept
{
    return _mm_sqrt_ps(value);
}

[[gnu::always_inline]] inline __m128 inv_sqrt_128(__m128 value) noexcept
{
    return _mm_rsqrt_ps(value);
}

#if defined(__FMA__)

[[gnu::always_inline]] inline __m128 fmadd_128(__m128 a, __m128 b, __m128 c) noexcept
{
    return _mm_fmadd_ps(a, b, c);
}

#else

[[gnu::always_inline]] inline __m128 fmadd_128(__m128 a, __m128 b, __m128 c) noexcept
{
    return _mm_add_ps(_mm_mul_ps(a, b), c);
}

#endif


// no native cube root function available, must be done manually (_mm_cbrt_ps provided by SVML, only available for Intel Compilers)
[[gnu::always_inline]] inline __m128 cbrt_128(__m128 a) noexcept
{
    // xn = xc - f(xc) / f'(xc)
    // writing a basic scalar version first
    return a;
}

// solving sine for any given value using Taylor Polynomial(WIP)
[[gnu::always_inline]] inline __m128 sin_128(__m128 a) noexcept
{
    // x - x^3/3! + x^5/5! - x^7/7! - ... going past x^7/7! will increase the precision
    return a;
}

[[gnu::always_inline]] inline __m128 cos_128(__m128 a) noexcept
{
    // 1 - x^2/2! - x^4/4! + x^6/6! + ... going past x^6/6! will increase the precision
    return a;
}

// ---- AVX2 256-bit Functions ----

[[gnu::always_inline]] inline void multiply_floats_256(const float a[8], const float b[8], float result[8]) noexcept
{
    __m256 arr_a {_mm256_loadu_ps(a)};
    __m256 arr_b {_mm256_loadu_ps(b)};

    __m256 calculate {_mm256_mul_ps(arr_a, arr_b)};
    _mm256_storeu_ps(result, calculate);
}

[[gnu::always_inline]] inline void add_floats_256(const float a[8], const float b[8], float result[8]) noexcept
{
    __m256 arr_a {_mm256_loadu_ps(a)};
    __m256 arr_b {_mm256_loadu_ps(b)};

    __m256 calculate {_mm256_add_ps(arr_a, arr_b)};
    _mm256_storeu_ps(result, calculate);
}

[[gnu::always_inline]] inline void array_multiply_scalar_256(float* a, const std::size_t n, const float scalar) noexcept
{
    const __m256 arr_scalar {_mm256_set1_ps(scalar)};
    std::size_t i {0};
    for (; i + 7 < n; i += 8)
    {
        __m256 arr_a = _mm256_loadu_ps(&a[i]);

        __m256 calculate = _mm256_mul_ps(arr_a, arr_scalar);
        _mm256_storeu_ps(&a[i], calculate);
    }

    // process remainder values
    for (; i < n; ++i)
    {
        a[i] *= scalar;
    }
}

[[gnu::always_inline]] inline void array_add_scalar_256(float* a, const std::size_t n, const float scalar) noexcept
{
    const __m256 arr_scalar {_mm256_set1_ps(scalar)};
    std::size_t i {0};
    for (; i + 7 < n; i += 8)
    {
        __m256 arr_a = _mm256_loadu_ps(&a[i]);

        __m256 calculate = _mm256_add_ps(arr_a, arr_scalar);
        _mm256_storeu_ps(&a[i], calculate);
    }

    // process remainder values
    for (; i < n; ++i)
    {
        a[i] += scalar;
    }
}

[[gnu::always_inline]] inline __m256 min_256(__m256 a, __m256 b) noexcept
{
    return _mm256_min_ps(a, b);
}

[[gnu::always_inline]] inline __m256 max_256(__m256 a, __m256 b) noexcept
{
    return _mm256_max_ps(a, b);
}

[[gnu::always_inline]] inline __m256 clamp_256(__m256 value, __m256 min_val, __m256 max_val) noexcept
{
#ifndef NDEBUG

    __m256 cmp {_mm256_cmp_ps(min_val, max_val, _CMP_LE_OQ)}; // _CMP_LE_OQ: comparison less than or equal ordered, quite
    // 0xFF 8 1's or 0's
    assert(_mm256_movemask_ps(cmp) == 0xFF && "clamp_256: min_val must be <= max_val");

#endif

    return _mm256_max_ps(min_val, _mm256_min_ps(value, max_val));
}

[[gnu::always_inline]] inline __m256 sqrt_256(__m256 value) noexcept
{
    return _mm256_sqrt_ps(value);
}

[[gnu::always_inline]] inline __m256 inv_sqrt_256(__m256 value) noexcept
{
    return _mm256_rsqrt_ps(value);
}

#if defined(__FMA__)

[[gnu::always_inline]] inline __m256 fmadd_256(__m256 a, __m256 b, __m256 c) noexcept
{
    return _mm256_fmadd_ps(a, b, c);
}

#else

[[gnu::always_inline]] inline __m256 fmadd_256(__m256 a, __m256 b, __m256 c) noexcept
{
    return _mm256_add_ps(_mm256_mul_ps(a, b), c);
}

#endif


// no native cube root function available, must be done manually (_mm256_cbrt_ps provided by SVML, only available for Intel Compilers)
[[gnu::always_inline]] inline __m256 cbrt_256(__m256 a) noexcept
{
    return a;
}

// solving sine for any given value using Taylor Polynomial(WIP)
[[gnu::always_inline]] inline __m256 sin_256(__m256 a) noexcept
{
    return a;
}

}// namespace fmx

