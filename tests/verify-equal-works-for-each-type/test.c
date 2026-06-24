// This test is a collection of simple VERIFY_EQUAL() for each supported
// datatype. We want this test...
// - to pass
// - to generate zero compiler warnings.
//

#define PREUVE_IMPLEMENTATION
#include "preuve.h"

#include <float.h>
#include <limits.h>
#include <stdatomic.h>
#include <stdint.h>

#define GENERATE_TEST_CASE(TYPE, MIN_VAL, MAX_VAL)                                                                     \
    {                                                                                                                  \
        TYPE a = MIN_VAL;                                                                                              \
        TYPE b = MAX_VAL;                                                                                              \
        VERIFY_EQUAL(a, a);                                                                                            \
        VERIFY_EQUAL(b, b);                                                                                            \
    }

TEST("no warning", "verify_equal for all C datatype"){
    // clang-format off
    // Character Types
    GENERATE_TEST_CASE(char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(const char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(volatile char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(const volatile char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(_Atomic char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(const _Atomic char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(volatile _Atomic char, CHAR_MIN, CHAR_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic char, CHAR_MIN, CHAR_MAX)

    // Signed Character Types
    GENERATE_TEST_CASE(signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(const signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(volatile signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(const volatile signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(_Atomic signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(const _Atomic signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(volatile _Atomic signed char, SCHAR_MIN, SCHAR_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic signed char, SCHAR_MIN, SCHAR_MAX)

    // Unsigned Character Types
    GENERATE_TEST_CASE(unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(const unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(volatile unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(const volatile unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(_Atomic unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(const _Atomic unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(volatile _Atomic unsigned char, 0, UCHAR_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic unsigned char, 0, UCHAR_MAX)

    // Short Integer Types
    GENERATE_TEST_CASE(short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(const short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(volatile short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(const volatile short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(_Atomic short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(const _Atomic short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(volatile _Atomic short, SHRT_MIN, SHRT_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic short, SHRT_MIN, SHRT_MAX)

    // Unsigned Short Integer Types
    GENERATE_TEST_CASE(unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(const unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(volatile unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(const volatile unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(_Atomic unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(const _Atomic unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(volatile _Atomic unsigned short, 0, USHRT_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic unsigned short, 0, USHRT_MAX)

    // Integer Types
    GENERATE_TEST_CASE(int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(const int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(volatile int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(const volatile int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(_Atomic int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(const _Atomic int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(volatile _Atomic int, INT_MIN, INT_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic int, INT_MIN, INT_MAX)

    // Unsigned Integer Types
    GENERATE_TEST_CASE(unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(const unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(volatile unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(const volatile unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(_Atomic unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(const _Atomic unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(volatile _Atomic unsigned int, 0, UINT_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic unsigned int, 0, UINT_MAX)

    // Long Integer Types
    GENERATE_TEST_CASE(long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(const long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(volatile long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(const volatile long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(_Atomic long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(const _Atomic long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(volatile _Atomic long, LONG_MIN, LONG_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic long, LONG_MIN, LONG_MAX)

    // Unsigned Long Integer Types
    GENERATE_TEST_CASE(unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(const unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(volatile unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(const volatile unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(_Atomic unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(const _Atomic unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(volatile _Atomic unsigned long, 0, ULONG_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic unsigned long, 0, ULONG_MAX)

    // Long Long Integer Types
    GENERATE_TEST_CASE(long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(const long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(volatile long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(const volatile long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(_Atomic long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(const _Atomic long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(volatile _Atomic long long, LLONG_MIN, LLONG_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic long long, LLONG_MIN, LLONG_MAX)

    // Unsigned Long Long Integer Types
    GENERATE_TEST_CASE(unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(const unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(volatile unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(const volatile unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(_Atomic unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(const _Atomic unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(volatile _Atomic unsigned long long, 0, ULLONG_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic unsigned long long, 0, ULLONG_MAX)

    // Single-Precision Floating-Point Types
    GENERATE_TEST_CASE(float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(const float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(volatile float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(const volatile float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(_Atomic float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(const _Atomic float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(volatile _Atomic float, -FLT_MAX, FLT_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic float, -FLT_MAX, FLT_MAX)

    // Double-Precision Floating-Point Types
    GENERATE_TEST_CASE(double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(const double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(volatile double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(const volatile double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(_Atomic double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(const _Atomic double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(volatile _Atomic double, -DBL_MAX, DBL_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic double, -DBL_MAX, DBL_MAX)

    // Fixed-Width 8-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(const int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(volatile int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(const volatile int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(_Atomic int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(const _Atomic int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(volatile _Atomic int8_t, INT8_MIN, INT8_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic int8_t, INT8_MIN, INT8_MAX)

    // Fixed-Width Unsigned 8-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(const uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(volatile uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(const volatile uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(_Atomic uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(const _Atomic uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(volatile _Atomic uint8_t, 0, UINT8_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic uint8_t, 0, UINT8_MAX)

    // Fixed-Width 16-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(const int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(volatile int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(const volatile int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(_Atomic int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(const _Atomic int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(volatile _Atomic int16_t, INT16_MIN, INT16_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic int16_t, INT16_MIN, INT16_MAX)

    // Fixed-Width Unsigned 16-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(const uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(volatile uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(const volatile uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(_Atomic uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(const _Atomic uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(volatile _Atomic uint16_t, 0, UINT16_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic uint16_t, 0, UINT16_MAX)

    // Fixed-Width 32-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(const int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(volatile int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(const volatile int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(_Atomic int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(const _Atomic int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(volatile _Atomic int32_t, INT32_MIN, INT32_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic int32_t, INT32_MIN, INT32_MAX)

    // Fixed-Width Unsigned 32-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(const uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(volatile uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(const volatile uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(_Atomic uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(const _Atomic uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(volatile _Atomic uint32_t, 0, UINT32_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic uint32_t, 0, UINT32_MAX)

    // Fixed-Width 64-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(const int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(volatile int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(const volatile int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(_Atomic int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(const _Atomic int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(volatile _Atomic int64_t, INT64_MIN, INT64_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic int64_t, INT64_MIN, INT64_MAX)

    // Fixed-Width Unsigned 64-Bit Integer Types (<stdint.h>)
    GENERATE_TEST_CASE(uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(const uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(volatile uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(const volatile uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(_Atomic uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(const _Atomic uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(volatile _Atomic uint64_t, 0, UINT64_MAX)
    GENERATE_TEST_CASE(const volatile _Atomic uint64_t, 0, UINT64_MAX)
    // clang-format on
}

#define GENERATE_PTR_TEST_CASE(PTR_TYPE)                                                                               \
    {                                                                                                                  \
        PTR_TYPE a = (PTR_TYPE)0;                                                                                      \
        PTR_TYPE b = (PTR_TYPE)1;                                                                                      \
        VERIFY_EQUAL(a, a);                                                                                            \
        VERIFY_EQUAL(b, b);                                                                                            \
    }

TEST("no warning", "verify_equal for all pointers attributes")
{
    // clang-format off

    // 1. Pointing to standard int
    GENERATE_PTR_TEST_CASE(int *)
    GENERATE_PTR_TEST_CASE(int * const)
    GENERATE_PTR_TEST_CASE(int * volatile)
    GENERATE_PTR_TEST_CASE(int * const volatile)
    GENERATE_PTR_TEST_CASE(int * _Atomic)
    GENERATE_PTR_TEST_CASE(int * const _Atomic)
    GENERATE_PTR_TEST_CASE(int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(int * const volatile _Atomic)

    // 2. Pointing to const int
    GENERATE_PTR_TEST_CASE(const int *)
    GENERATE_PTR_TEST_CASE(const int * const)
    GENERATE_PTR_TEST_CASE(const int * volatile)
    GENERATE_PTR_TEST_CASE(const int * const volatile)
    GENERATE_PTR_TEST_CASE(const int * _Atomic)
    GENERATE_PTR_TEST_CASE(const int * const _Atomic)
    GENERATE_PTR_TEST_CASE(const int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(const int * const volatile _Atomic)

    // 3. Pointing to volatile int
    GENERATE_PTR_TEST_CASE(volatile int *)
    GENERATE_PTR_TEST_CASE(volatile int * const)
    GENERATE_PTR_TEST_CASE(volatile int * volatile)
    GENERATE_PTR_TEST_CASE(volatile int * const volatile)
    GENERATE_PTR_TEST_CASE(volatile int * _Atomic)
    GENERATE_PTR_TEST_CASE(volatile int * const _Atomic)
    GENERATE_PTR_TEST_CASE(volatile int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(volatile int * const volatile _Atomic)

    // 4. Pointing to const volatile int
    GENERATE_PTR_TEST_CASE(const volatile int *)
    GENERATE_PTR_TEST_CASE(const volatile int * const)
    GENERATE_PTR_TEST_CASE(const volatile int * volatile)
    GENERATE_PTR_TEST_CASE(const volatile int * const volatile)
    GENERATE_PTR_TEST_CASE(const volatile int * _Atomic)
    GENERATE_PTR_TEST_CASE(const volatile int * const _Atomic)
    GENERATE_PTR_TEST_CASE(const volatile int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(const volatile int * const volatile _Atomic)

#ifdef _MSC_VER // MSVC support for _Atomic pointers is shaky. Let's remove this warning for now.
#pragma warning(push)
#pragma warning(disable: 4090)
#endif

    // 5. Pointing to _Atomic int
    GENERATE_PTR_TEST_CASE(_Atomic int *)
    GENERATE_PTR_TEST_CASE(_Atomic int * const)
    GENERATE_PTR_TEST_CASE(_Atomic int * volatile)
    GENERATE_PTR_TEST_CASE(_Atomic int * const volatile)
    GENERATE_PTR_TEST_CASE(_Atomic int * _Atomic)
    GENERATE_PTR_TEST_CASE(_Atomic int * const _Atomic)
    GENERATE_PTR_TEST_CASE(_Atomic int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(_Atomic int * const volatile _Atomic)

    // 6. Pointing to const _Atomic int
    GENERATE_PTR_TEST_CASE(const _Atomic int *)
    GENERATE_PTR_TEST_CASE(const _Atomic int * const)
    GENERATE_PTR_TEST_CASE(const _Atomic int * volatile)
    GENERATE_PTR_TEST_CASE(const _Atomic int * const volatile)
    GENERATE_PTR_TEST_CASE(const _Atomic int * _Atomic)
    GENERATE_PTR_TEST_CASE(const _Atomic int * const _Atomic)
    GENERATE_PTR_TEST_CASE(const _Atomic int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(const _Atomic int * const volatile _Atomic)

    // 7. Pointing to volatile _Atomic int
    GENERATE_PTR_TEST_CASE(volatile _Atomic int *)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * const)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * volatile)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * const volatile)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * _Atomic)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * const _Atomic)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(volatile _Atomic int * const volatile _Atomic)

    // 8. Pointing to const volatile _Atomic int
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int *)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * const)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * volatile)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * const volatile)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * _Atomic)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * const _Atomic)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * volatile _Atomic)
    GENERATE_PTR_TEST_CASE(const volatile _Atomic int * const volatile _Atomic)

#ifdef _MSC_VER
#pragma warning(pop)
#endif
    // clang-format on
}
