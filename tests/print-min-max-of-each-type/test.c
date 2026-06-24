// Let's make sure we can print default C datatype
// This test simply print the MIN and MAX value of each C type.

#define PREUVE_NO_MAIN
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
        VERIFY_EQUAL(a, b);                                                                                            \
    }

TEST("print error", "Check if we can print all C datatype")
{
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

#ifdef _MSC_VER // MSVC support for _Atomic pointers is shaky. Let's remove this warning for now.
#pragma warning(push)
#pragma warning(disable: 4090)
#endif

    // pointers
    GENERATE_TEST_CASE(int *, NULL, (int *)(&(int){0}))
    GENERATE_TEST_CASE(const int *, NULL, (const int *)(&(int){0}))
    GENERATE_TEST_CASE(volatile int *, NULL, (volatile int *)(&(int){0}))
    GENERATE_TEST_CASE(const volatile int *, NULL, (const volatile int *)(&(int){0}))
    GENERATE_TEST_CASE(_Atomic int *, NULL, (_Atomic int *)(&(int){0}))
    GENERATE_TEST_CASE(const _Atomic int *, NULL, (const _Atomic int *)(&(int){0}))
    GENERATE_TEST_CASE(volatile _Atomic int *, NULL, (volatile _Atomic int *)(&(int){0}))
    GENERATE_TEST_CASE(const volatile _Atomic int *, NULL, (const volatile _Atomic int *)(&(int){0}))
#ifdef _MSC_VER
#pragma warning(pop)
#endif

    // enum (typically will be seen as a `int`)
    typedef enum  { COLOR_RED, COLOR_BLUE}TestColor_t;
    GENERATE_TEST_CASE(TestColor_t, COLOR_RED, COLOR_BLUE)

    // clang-format on
}

int main(int argc, char *argv[])
{
    preuve_main(argc, argv);
    // For this test, we want to have failing test cases to see there output.
    // Normally, when a test cases fails, preuve returns non-zero.
    // In this case, we want to bypass this behaviour.
    return 0;
}
