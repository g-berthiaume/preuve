#pragma once
///
///   ╔════════════╗
///   ║ Preuve     ║  A simple and ergonomic unit tests framework.
///   ╚════════════╝
///
///   C11 and up.
///   Single header library.
///   Works on Linux, Windows and MacOS.
///   Works with GCC, Clang and MSVC.
///   No warnings; even with `-Wall -Wextra -Wpedantic -Wconversion` or `/W4`.
///   No dynamic memory allocation; everything is statically allocated.
///   Support unicode tests name (even on Windows).
///   Debugger aware; A failing test will trigger a breakpoint.
///   Define your tests anywhere in your project.
///
///
///   LEARN HOW TO USE
///   ────────────────────────────────────────────────────────────────────────────
///
///   Here's an example of a test you might want to do:
///
///    1 |  #define PREUVE_IMPLEMENTATION
///    2 |  #include "preuve.h"
///    3 |
///    4 |  TEST("strtol is 🔥", "it should parse negative numbers")
///    5 |  {
///    6 |      errno = 0;
///    7 |      long num = strtol("-123", NULL, 10);
///    8 |      VERIFY_EQUAL(num, -123);
///    9 |      VERIFY_EQUAL(errno, 0);
///   10 |  }
///   11 |
///
///
///   You can compile it with the following command:
///
///     $ gcc mytest.c -o run_test
///     $ ./run_test
///
///     Starting 1 test across 1 file.
///     ──────────────────────────────────────────────────────────────
///
///      🗸 strtol is 🔥::it should parse negative numbers (2 verifies)
///
///     ──────────────────────────────────────────────────────────────
///     Summary: 1 tests run with 1 passed, 0 failed, 0 skipped.
///
///
///   Notice that you don't need a `main()` function; it's included.
///   Notice that you don't need to invoke this tests; it's done automatically.
///   Notice that unicode strings works out of the box (even on windows).
///
///
///
///   LEARN HOW IT WORKS
///   ────────────────────────────────────────────────────────────────────────────
///
///   preuve.h use a collection of tricks to make the experience more ergonomic.
///
///   To better understand those tricks, let's see what happens under the hood when
///   you declare a test case using the `TEST()` macro.
///
///
///         TEST("test suite name", "test name")
///         {
///             // Nothing
///         }
///
///
///   Expended version (simplified):
///
///
///         static void test_func_1(void);
///
///         static void PREUVE_add_test_1(void) __EXECUTE_THIS_BEFORE_MAIN__
///         {
///             static Preuve_TestCase_t test_case_1 = {0}
///
///             test_case_1 = (Preuve_TestCase_t){
///                 .test_suite_name = "test suite name",
///                 .test_name = "test name",
///                 .test_func = test_func_1,
///                 .file_name = __FILE__,
///                 .line = __LINE__,
///             };
///             preuve_test_case_list_add(&PREUVE_GLOBAL_tests_cases_list, test_case_1);
///         }
///
///         static void test_func_1(void)
///         {
///             // Nothing
///         }
///
///
///   We first declare the test function (`test_func_1`).
///   Then we declare a function (`PREUVE_add_test_1`) that creates a test cases object
///   and append it to a linked list of test cases (`PREUVE_GLOBAL_tests_cases_list`).
///   This function is tagged with a compiler-specific attribute that ask the linker to
///   put them in a specific area of memory so they get called before the program enters
///   the `main()`.
///   Finally, we let the user define the test function.
///
///   Therefore, `preuve_main()` only job is to go through this linked list and execute
///   the tests case 1 by 1.
///
///
///   CHANGELOG:
///   ────────────────────────────────────────────────────────────────────────────
#define PREUVE_VERSION "1.1"
///
///   1.1 - 2026-06-20 - Clean the library to make it public.
///                      Add support to MSVC (CL).
///                      Make sure unicode works on windows.
///
///   1.0 - 2026-03-12 - Initial version
///
///
///   ────────────────────────────────────────────────────────────────────────────
///   This is free and unencumbered software released into the public domain.
///   For more information, please refer to <http://unlicense.org/>
///   SPDX: Unlicense
///
///   Copyright (c) g-berthiaume
///   ────────────────────────────────────────────────────────────────────────────
///

#if !defined(__STDC_VERSION__) || __STDC_VERSION__ < 201112L
#error "This project requires C11 or later. Please compile with `-std=c11` or `/std:c11` or higher."
#endif

#include <ctype.h>
#include <float.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

////////////
////////////
////////////
////////////
//////////// PREUVE API
////////////
////////////
////////////
////////////

// clang-format off
#if !defined(PREUVE_API_WITH_PREFIX) //< Define this if you don't want the short version of the API.

    #define TEST                     PREUVE_TEST                   // e.g. TEST("my test suite", "my test case")
    #define SKIP_TEST                PREUVE_SKIP_TEST              // e.g. SKIP_TEST("my test suite", "my test case")

    #define VERIFY                   PREUVE_VERIFY                 // e.g. VERIFY(a == 1)
    #define VERIFY_TRUE              PREUVE_VERIFY_TRUE            // e.g. VERIFY_TRUE(a == 1)
    #define VERIFY_FALSE             PREUVE_VERIFY_FALSE           // e.g. VERIFY_FALSE(a != 1)
    #define VERIFY_NULL              PREUVE_VERIFY_NULL            // e.g. VERIFY_NULL(ptr)
    #define VERIFY_NOT_NULL          PREUVE_VERIFY_NOT_NULL        // e.g. VERIFY_NOT_NULL(ptr)
    #define VERIFY_EQUAL             PREUVE_VERIFY_EQUAL           // e.g. VERIFY_EQUAL(a, b)
    #define VERIFY_NOT_EQUAL         PREUVE_VERIFY_NOT_EQUAL       // e.g. VERIFY_NOT_EQUAL(a, b)
    #define VERIFY_EQUAL_CSTR        PREUVE_VERIFY_EQUAL_CSTR      // e.g. VERIFY_EQUAL_CSTR(str, "my string")
    #define VERIFY_NOT_EQUAL_CSTR    PREUVE_VERIFY_NOT_EQUAL_CSTR  // e.g. VERIFY_NOT_EQUAL_CSTR(str, "my string")
    #define VERIFY_EQUAL_ARRAY       PREUVE_VERIFY_EQUAL_ARRAY     // e.g. VERIFY_EQUAL_ARRAY(count_of(a), a, count_of(b), b)
    #define VERIFY_NOT_EQUAL_ARRAY   PREUVE_VERIFY_NOT_EQUAL_ARRAY // e.g. VERIFY_NOT_EQUAL_ARRAY(count_of(a), a, count_of(b), b)

#endif // !defined(PREUVE_API_WITH_PREFIX)

#define PREUVE_TEST(TEST_SUITE_NAME, TEST_CASE_NAME)                     PREUVE__IMPL_TEST("" TEST_SUITE_NAME, "" TEST_CASE_NAME, /* skip = */ 0)
#define PREUVE_SKIP_TEST(TEST_SUITE_NAME, TEST_CASE_NAME)                PREUVE__IMPL_TEST("" TEST_SUITE_NAME, "" TEST_CASE_NAME, /* skip = */ 1)

#define PREUVE_VERIFY(COND)                                              PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY",                 COND, !=, 0)
#define PREUVE_VERIFY_TRUE(COND)                                         PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY_TRUE",            COND, !=, 0)
#define PREUVE_VERIFY_FALSE(COND)                                        PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY_FALSE",           COND, ==, 0)
#define PREUVE_VERIFY_NULL(VAL)                                          PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY_NULL",            VAL, ==, NULL)
#define PREUVE_VERIFY_NOT_NULL(VAL)                                      PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY_NOT_NULL",        VAL, !=, NULL)
#define PREUVE_VERIFY_EQUAL(LEFT, RIGHT)                                 PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY_EQUAL",           LEFT, ==, RIGHT)
#define PREUVE_VERIFY_NOT_EQUAL(LEFT, RIGHT)                             PREUVE__IMPL_VERIFY_EQUAL_VALUE("VERIFY_NOT_EQUAL",       LEFT, !=, RIGHT)
#define PREUVE_VERIFY_EQUAL_CSTR(LEFT, RIGHT)                            PREUVE__IMPL_VERIFY_EQUAL_CSTR("VERIFY_EQUAL_CSTR",       LEFT, RIGHT, /* Pass if equal = */ 1)
#define PREUVE_VERIFY_NOT_EQUAL_CSTR(LEFT, RIGHT)                        PREUVE__IMPL_VERIFY_EQUAL_CSTR("VERIFY_NOT_EQUAL_CSTR",   LEFT, RIGHT, /* Pass if equal = */ 0)
#define PREUVE_VERIFY_EQUAL_ARRAY(LEFT_LEN, LEFT, RIGHT_LEN, RIGHT)      PREUVE__IMPL_VERIFY_EQUAL_ARRAY("VERIFY_EQUAL_ARRAY",     LEFT_LEN, LEFT, RIGHT_LEN, RIGHT, /* Pass if equal = */ 1)
#define PREUVE_VERIFY_NOT_EQUAL_ARRAY(LEFT_LEN, LEFT, RIGHT_LEN, RIGHT)  PREUVE__IMPL_VERIFY_EQUAL_ARRAY("VERIFY_NOT_EQUAL_ARRAY", LEFT_LEN, LEFT, RIGHT_LEN, RIGHT, /* Pass if equal = */ 0)

// clang-format on

////////////
////////////
////////////
////////////
//////////// PREUVE API INTERNALS
//////////// (As a user, you don't need to worry about this)
////////////
////////////
////////////

#ifdef _WIN32
    #define PREUVE__ON_WINDOWS 1
#endif
#ifdef __APPLE__
    #define PREUVE__ON_MAC 1
#endif
#ifdef __linux__
    #define PREUVE__ON_LINUX 1
#endif

// :: Macros
#define PREUVE__COUNT_OF(...)               ((ptrdiff_t)(sizeof(__VA_ARGS__) / sizeof(*__VA_ARGS__)))
#define PREUVE__CONCAT(A, B)                PREUVE__IMPL_CONCAT(A, B)
#define PREUVE__CONCAT3(A, B, C)            PREUVE__IMPL_CONCAT3(A, B, C)
#define PREUVE__MIN(A, B)                   (((A) < (B)) ? (A) : (B))
#define PREUVE__CLAMP(X, LOW, HIGH)         (((X) > (HIGH)) ? (HIGH) : (((X) < (LOW)) ? (LOW) : (X)))
#define PREUVE__STRINGIFY(S)                PREUVE__IMPL_STRINGIFY(S)
#define PREUVE__STRINGIFY_PAIR(S1, SEP, S2) PREUVE__IMPL_STRINGIFY(S1) SEP PREUVE__IMPL_STRINGIFY(S2)

#define PREUVE__IMPL_CONCAT(A, B)           A##B
#define PREUVE__IMPL_CONCAT3(A, B, C)       A##B##C
#define PREUVE__IMPL_STRINGIFY(S)           #S

// :: typeof
// check the type of a variable
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L // Complied in C23
    #define PREUVE__TYPEOF(X) typeof(X)
#elif defined(_MSC_VER) || defined(__GNUC__) || defined(__clang__)
    #define PREUVE__TYPEOF(X) __typeof__(X)
#else
    #error "Preuve requires support for `typeof()` or an equivalent."
#endif

// :: DEBUG_BREAK
// Trigger as if it was a debugger breakpoint
#if defined(_MSC_VER) // msvc (CL.exe)
    #define PREUVE__DEBUG_BREAK() __debugbreak()
#else // clang and gcc
    #define PREUVE__DEBUG_BREAK() __builtin_trap()
#endif

// :: ASSERT
// If this triggers, you found a `preuve.h` bug. Sorry ! (¬_¬")
#if defined(__GNUC__)
    #define PREUVE__ASSERT(COND)                                                                                       \
    while (!(COND))                                                                                                    \
    __builtin_trap()
#elif defined(_MSC_VER)
    #define PREUVE__ASSERT(COND)                                                                                       \
    while (!(COND))                                                                                                    \
    __debugbreak()
#else
    #define PREUVE__ASSERT(COND)                                                                                       \
    while (!(C))                                                                                                       \
    *(volatile int *)0 = 0
#endif

// :: Color
#define PREUVE__COLOR_LIT_BLK       "\x1B[0;30m"
#define PREUVE__COLOR_LIT_RED       "\x1B[0;31m"
#define PREUVE__COLOR_LIT_GRN       "\x1B[0;32m"
#define PREUVE__COLOR_LIT_YEL       "\x1B[0;33m"
#define PREUVE__COLOR_LIT_BLU       "\x1B[0;34m"
#define PREUVE__COLOR_LIT_MAG       "\x1B[0;35m"
#define PREUVE__COLOR_LIT_CYN       "\x1B[0;36m"
#define PREUVE__COLOR_LIT_DIM_WHITE "\x1B[2;37m"
#define PREUVE__COLOR_LIT_RESET     "\x1B[0m"

typedef enum
{
    PREUVE__COLOR_FN_RESET = 0,
    PREUVE__COLOR_FN_LEFT,
    PREUVE__COLOR_FN_RIGHT,
    PREUVE__COLOR_FN_PASSED,
    PREUVE__COLOR_FN_FAILED,
    PREUVE__COLOR_FN_SKIPPED,
    PREUVE__COLOR_FN_PALE,
} Preuve_ColorFn_t;

// :: Str
// String slice
typedef struct
{
    uint8_t  *ptr;
    ptrdiff_t len;
} Preuve_Str_t;

// :: StrBuffer
// String buffer
typedef struct
{
    Preuve_Str_t *ptr;
    ptrdiff_t     len;
    ptrdiff_t     cap;
} Preuve_StrBuffer_t;

// :: STRL
// Helper macro to build a string slice from a string literal
//
//      Preuve_Str_t my_str = PREUVE__STRL("hey!");
//
#define PREUVE__STRL(...)                                                                                              \
    (Preuve_Str_t) { .ptr = (uint8_t *)(__VA_ARGS__), .len = (PREUVE__COUNT_OF(__VA_ARGS__) - 1) }

// :: String parsing utilities
typedef struct
{
    Preuve_Str_t head;
    Preuve_Str_t tail;
} Preuve_PairStr_t;

Preuve_Str_t     preuve_str_from_cstr(char const *cstr);
bool             preuve_str_equal(Preuve_Str_t a, Preuve_Str_t b);
ptrdiff_t        preuve_str_first_mismatch(Preuve_Str_t a, Preuve_Str_t b);
Preuve_PairStr_t preuve_str_cut(Preuve_Str_t str, ptrdiff_t count);

// :: OutStream
// Allows you to stream bytes to the console.
// Don't forget to flush!
typedef struct Preuve_OutStream Preuve_OutStream_t;
struct Preuve_OutStream
{
    Preuve_Str_t buffer;
    ptrdiff_t    end;
    void        *os_context;
    void (*flush)(Preuve_OutStream_t *stream);
    bool is_console;
};

void preuve_print_char(Preuve_OutStream_t *stream, char value, ptrdiff_t repeat);
void preuve_print_u8(Preuve_OutStream_t *stream, uint8_t value);
void preuve_print_str(Preuve_OutStream_t *stream, Preuve_Str_t str);

// :: Any
// Allows to contains any default C type.
typedef enum
{
    PREUVE__TYPE_NONE = 0,
    PREUVE__TYPE_BOOL,
    PREUVE__TYPE_CHAR,
    PREUVE__TYPE_SCHAR,
    PREUVE__TYPE_UCHAR,
    PREUVE__TYPE_SHORT,
    PREUVE__TYPE_USHORT,
    PREUVE__TYPE_INT,
    PREUVE__TYPE_UINT,
    PREUVE__TYPE_LONG,
    PREUVE__TYPE_ULONG,
    PREUVE__TYPE_LONG_LONG,
    PREUVE__TYPE_ULONG_LONG,
    PREUVE__TYPE_FLOAT,
    PREUVE__TYPE_DOUBLE,
    PREUVE__TYPE_LONG_DOUBLE,
    PREUVE__TYPE_PTR_VOID,
    PREUVE__TYPE_CONST_PTR_VOID,
} Preuve_Type_t;

typedef struct
{
    Preuve_Type_t type;
    union {
        bool               a_bool;
        char               a_char;
        signed char        a_schar;
        unsigned char      a_uchar;
        short              a_short;
        unsigned short     a_ushort;
        int                a_int;
        unsigned int       a_uint;
        long               a_long;
        unsigned long      a_ulong;
        long long          a_llong;
        unsigned long long a_ullong;
        float              a_float;
        double             a_double;
        void              *a_ptr_void;
        void const        *a_const_ptr_void;
    } as;
} Preuve_AnyValue_t;

// clang-format off
static inline Preuve_AnyValue_t preuve_any_bool(bool value) {                                       return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_BOOL,           .as = {.a_bool = value }                         }; }
static inline Preuve_AnyValue_t preuve_any_char(char value) {                                       return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_CHAR,           .as = {.a_char = value }                         }; }
static inline Preuve_AnyValue_t preuve_any_signed_char(signed char value) {                         return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_SCHAR,          .as = {.a_schar = value }                        }; }
static inline Preuve_AnyValue_t preuve_any_unsigned_char(unsigned char value) {                     return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_UCHAR,          .as = {.a_uint = value }                         }; }
static inline Preuve_AnyValue_t preuve_any_short(short value) {                                     return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_SHORT,          .as = {.a_short = value }                        }; }
static inline Preuve_AnyValue_t preuve_any_unsigned_short(unsigned short value) {                   return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_USHORT,         .as = {.a_ushort = value }                       }; }
static inline Preuve_AnyValue_t preuve_any_int(int value) {                                         return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_INT,            .as = {.a_int = value }                          }; }
static inline Preuve_AnyValue_t preuve_any_unsigned_int(unsigned int value) {                       return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_UINT,           .as = {.a_uint = value }                         }; }
static inline Preuve_AnyValue_t preuve_any_long(long value) {                                       return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_LONG,           .as = {.a_long = value }                         }; }
static inline Preuve_AnyValue_t preuve_any_unsigned_long(unsigned long value) {                     return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_ULONG,          .as = {.a_ulong = value }                        }; }
static inline Preuve_AnyValue_t preuve_any_long_long(long long value) {                             return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_LONG_LONG,      .as = {.a_llong = value }                        }; }
static inline Preuve_AnyValue_t preuve_any_unsigned_long_long(unsigned long long value) {           return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_ULONG_LONG,     .as = {.a_ullong = value }                       }; }
static inline Preuve_AnyValue_t preuve_any_float(float value) {                                     return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_FLOAT,          .as = {.a_float = value }                        }; }
static inline Preuve_AnyValue_t preuve_any_double(double value) {                                   return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_DOUBLE,         .as = {.a_double = value }                       }; }
static inline Preuve_AnyValue_t preuve_any_ptr_void(void *value) {                                  return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_PTR_VOID,       .as = {.a_ptr_void = value }                     }; }
static inline Preuve_AnyValue_t preuve_any_ptr_const_void(void const *value) {                      return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_CONST_PTR_VOID, .as = {.a_const_ptr_void = value }               }; }
static inline Preuve_AnyValue_t preuve_any_ptr_volatile_void(volatile void *value) {                return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_PTR_VOID,       .as = {.a_const_ptr_void = (void *)value }       }; }
static inline Preuve_AnyValue_t preuve_any_ptr_volatile_const_void(volatile void const *value) {    return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_CONST_PTR_VOID, .as = {.a_const_ptr_void = (void const *)value } }; }
static inline Preuve_AnyValue_t preuve_any_ptr_unknown(volatile void const *value) {                return (Preuve_AnyValue_t){ .type = PREUVE__TYPE_PTR_VOID,       .as = {.a_ptr_void = (void*)value }              }; }


// Force arithmetic promotion: decays enums to int for MSVC.
// Otherwise MSVC treats enums as separated types.
#ifdef _MSC_VER
  #define PREUVE__PROMOTE(x) ((x) + 0)
#else // gcc and clang
  #define PREUVE__PROMOTE(x) (x)
#endif


#define PREUVE_ANY_VALUE(VALUE)                                                                                                   \
    _Generic(PREUVE__PROMOTE(VALUE),                                                                                              \
        bool:                    preuve_any_bool,                                                                                 \
        char:                    preuve_any_char,                                                                                 \
        signed char:             preuve_any_signed_char,                                                                          \
        unsigned char:           preuve_any_unsigned_char,                                                                        \
        short:                   preuve_any_short,                                                                                \
        unsigned short:          preuve_any_unsigned_short,                                                                       \
        int:                     preuve_any_int,                                                                                  \
        unsigned int:            preuve_any_unsigned_int,                                                                         \
        long:                    preuve_any_long,                                                                                 \
        unsigned long:           preuve_any_unsigned_long,                                                                        \
        long long:               preuve_any_long_long,                                                                            \
        unsigned long long:      preuve_any_unsigned_long_long,                                                                   \
        float:                   preuve_any_float,                                                                                \
        double:                  preuve_any_double,                                                                               \
        void *:                  preuve_any_ptr_void,                                                                             \
        void const *:            preuve_any_ptr_const_void,                                                                       \
        volatile void *:         preuve_any_ptr_volatile_void,                                                                    \
        volatile void const *:   preuve_any_ptr_volatile_const_void,                                                              \
        default:                 preuve_any_ptr_unknown)((VALUE))
// clang-format on

// :: Test case
// A single test case to be run
typedef void Preuve_RunTests_t(void);

typedef struct Preuve_TestCase Preuve_TestCase_t;
struct Preuve_TestCase
{
    // Intrusive linked list that stores all tests cases
    Preuve_TestCase_t *next;

    // In which file the test cases is located
    Preuve_Str_t file_name;
    int32_t      line;

    // This store the tests case info and function
    //
    //      TEST(test_suite_name, test_name)
    //      {
    //          /* test_function */
    //      }
    //
    Preuve_Str_t       test_suite_name;
    Preuve_Str_t       test_name;
    Preuve_RunTests_t *test_function;

    // True if the test has been defined like this:
    //
    //      SKIP_TEST(test_suite_name, test_name)
    //      {
    //      }
    //
    bool should_skip;

    struct
    {
        int64_t verify_count;
        int64_t failed_verify_count;
    } result;
};

typedef enum
{
    PREUVE__TEST_CASE_RESULT_PASS = 0,
    PREUVE__TEST_CASE_RESULT_SKIP,
    PREUVE__TEST_CASE_RESULT_FAIL,
} Preuve_TestCaseResult_t;

// :: TestCaseList
// Linklist to store all registered tests
typedef struct
{
    Preuve_TestCase_t  head;
    Preuve_TestCase_t *last;
    ptrdiff_t          count;
} Preuve_TestCaseList_t;

void preuve_test_case_list_add(Preuve_TestCaseList_t *list, Preuve_TestCase_t *this_test_case);

// :: TestContext
// The test context is used to communicate between the test cases and the test runner.
typedef struct
{
    // Useful when running tests
    Preuve_OutStream_t *stream;
    Preuve_TestCase_t  *current_test_case;
    bool                is_debugger_active;
} Preuve_TestContext_t;

void preuve_print_test_case_result_header(Preuve_OutStream_t     *stream,
                                          Preuve_TestCaseResult_t result,
                                          Preuve_Str_t            test_suite_name,
                                          Preuve_Str_t            test_case_name,
                                          int64_t                 verify_statement_count);

typedef struct
{
    Preuve_Str_t verify_statement;
    Preuve_Str_t verify_left;
    Preuve_Str_t verify_op;
    Preuve_Str_t verify_right;
    Preuve_Str_t file_name;
    int          line_number;
} Preuve_VerifyInfo_t;

void preuve_print_verify_failed(Preuve_OutStream_t *stream,
                                Preuve_VerifyInfo_t info,
                                Preuve_AnyValue_t   left,
                                Preuve_AnyValue_t   right);

// :: Summary
// Summary of the tests
typedef struct
{
    int32_t tests_run;
    int32_t tests_passed;
    int32_t tests_failed;
    int32_t tests_skipped;
} Preuve_Summary_t;

Preuve_Summary_t preuve_main(int argc, char *argv[]);

// Initializer for MSVC and GCC/Clang.
// Ref:
// https://github.com/GNOME/glib/commit/db4df9908e0137c14f5aeeefba899240c4724970
// https://github.com/GNOME/glib/blob/219ece985ddb46bb94566f7dbff23a99d11347f8/glib/gconstructor.h#L57
// https://stackoverflow.com/questions/1113409/attribute-constructor-equivalent-in-vc
//
#ifdef __cplusplus
    #define PREUVE_INITIALIZER(f)                                                                                      \
    static void f(void);                                                                                               \
    struct f##_t_                                                                                                      \
    {                                                                                                                  \
        f##_t_(void) { f(); }                                                                                          \
    };                                                                                                                 \
    static f##_t_ f##_;                                                                                                \
    static void   f(void)

#elif defined(_MSC_VER) // msvc

    #pragma section(".CRT$XCU", read)
    #define PREUVE_INITIALIZER2_(f, p)                                                                                 \
    static void f(void);                                                                                               \
    __declspec(allocate(".CRT$XCU")) void (*f##_)(void) = f;                                                           \
    __pragma(comment(linker, "/include:" p #f "_")) static void f(void)

    // We need to account for differences between the mangling of symbols for x86
    // and x64/ARM/ARM64 programs, as symbols on x86 are prefixed with an underscore
    // but symbols on x64/ARM/ARM64 are not.
    #ifdef _WIN64
        #define PREUVE_INITIALIZER(f) PREUVE_INITIALIZER2_(f, "")
    #else
        #define PREUVE_INITIALIZER(f) PREUVE_INITIALIZER2_(f, "_")
    #endif

#else // gcc and clang
    #define PREUVE_INITIALIZER(f)                                                                                      \
    static void f(void) __attribute__((constructor));                                                                  \
    static void f(void)

#endif

// This is a global object that stores a linked list of tests.
// For more information, see the definition.
extern Preuve_TestCaseList_t PREUVE_GLOBAL_tests_cases_list;

// This global variable is used to communicate between the test cases VERIFY() and the test runner.
extern Preuve_TestContext_t PREUVE_GLOBAL_test_ctx;

// Implements the `TEST()` macro:
//
//      TEST("My test suites", "My tests cases")
//      {
//          // my test
//      }
//
#define PREUVE__IMPL_TEST(TEST_SUITE_NAME, TEST_CASE_NAME, SHOULD_SKIP)                                                \
    /* This function is our test case. */                                                                              \
    static void PREUVE__CONCAT(PREUVE_user_defined_test_function_, __LINE__)(void);                                    \
                                                                                                                       \
    /* This function will be called before we enter the `main()` function */                                           \
    /* Its role is to */                                                                                               \
    /* - init the global struct with our test case data */                                                             \
    /* - install our test case inside preuve global object. */                                                         \
    PREUVE_INITIALIZER(PREUVE__CONCAT(PREUVE_add_test_, __LINE__))                                                     \
    {                                                                                                                  \
        /* This global struct will store our test case and its context. */                                             \
        static Preuve_TestCase_t PREUVE__CONCAT(PREUVE_private_test_case_obj_, __LINE__) = {0};                        \
        PREUVE__CONCAT(PREUVE_private_test_case_obj_, __LINE__) = (Preuve_TestCase_t){                                 \
            .file_name = PREUVE__STRL(__FILE__),                                                                       \
            .line = (int32_t)__LINE__,                                                                                 \
            .test_suite_name = PREUVE__STRL(TEST_SUITE_NAME),                                                          \
            .test_name = PREUVE__STRL(TEST_CASE_NAME),                                                                 \
            .test_function = PREUVE__CONCAT(PREUVE_user_defined_test_function_, __LINE__),                             \
            .should_skip = (bool)(SHOULD_SKIP),                                                                        \
            .result = {0},                                                                                             \
        };                                                                                                             \
        preuve_test_case_list_add(&PREUVE_GLOBAL_tests_cases_list,                                                     \
                                  &PREUVE__CONCAT(PREUVE_private_test_case_obj_, __LINE__));                           \
    }                                                                                                                  \
    /* The user can now define the test function */                                                                    \
    static void PREUVE__CONCAT(PREUVE_user_defined_test_function_, __LINE__)(void)

#define PREUVE__INIT_VERIFY_INFO(STATEMENT, LEFT, OP, RIGHT, CURRENT_TEST_CASE)                                        \
    (Preuve_VerifyInfo_t)                                                                                              \
    {                                                                                                                  \
        .verify_statement = PREUVE__STRL(STATEMENT), .verify_left = PREUVE__STRL(PREUVE__STRINGIFY(LEFT)),             \
        .verify_op = PREUVE__STRL(PREUVE__STRINGIFY(OP)), .verify_right = PREUVE__STRL(PREUVE__STRINGIFY(RIGHT)),      \
        .file_name = (CURRENT_TEST_CASE)->file_name, .line_number = __LINE__,                                          \
    }

// Implements the `VERIFY_EQUAL()` macro:
//
//      VERIFY_EQUAL(12, 45);
//
#define PREUVE__IMPL_VERIFY_EQUAL_VALUE(STATEMENT, LEFT, OP, RIGHT)                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        Preuve_TestCase_t *PREUVE_current_test_case = PREUVE_GLOBAL_test_ctx.current_test_case;                        \
        PREUVE_current_test_case->result.verify_count += 1;                                                            \
                                                                                                                       \
        PREUVE__TYPEOF(LEFT) PREUVE_left_eval = (LEFT);                                                                \
        PREUVE__TYPEOF(RIGHT) PREUVE_right_eval = (RIGHT);                                                             \
                                                                                                                       \
        if (!(PREUVE_left_eval OP PREUVE_right_eval)) /* Did we failed ? */                                            \
        {                                                                                                              \
            if (PREUVE_current_test_case->result.failed_verify_count == 0)                                             \
            {                                                                                                          \
                /* We need to print the header before printing the details */                                          \
                preuve_print_test_case_result_header(PREUVE_GLOBAL_test_ctx.stream,                                    \
                                                     PREUVE__TEST_CASE_RESULT_FAIL,                                    \
                                                     PREUVE_current_test_case->test_suite_name,                        \
                                                     PREUVE_current_test_case->test_name,                              \
                                                     PREUVE_current_test_case->result.verify_count);                   \
            }                                                                                                          \
                                                                                                                       \
            Preuve_VerifyInfo_t PREUVE_info                                                                            \
                = PREUVE__INIT_VERIFY_INFO(STATEMENT, LEFT, OP, RIGHT, PREUVE_current_test_case);                      \
            Preuve_AnyValue_t PREUVE_left_value = PREUVE_ANY_VALUE(PREUVE_left_eval);                                  \
            Preuve_AnyValue_t PREUVE_right_value = PREUVE_ANY_VALUE(PREUVE_right_eval);                                \
            preuve_print_verify_failed(PREUVE_GLOBAL_test_ctx.stream,                                                  \
                                       PREUVE_info,                                                                    \
                                       PREUVE_left_value,                                                              \
                                       PREUVE_right_value);                                                            \
                                                                                                                       \
            PREUVE_current_test_case->result.failed_verify_count += 1;                                                 \
            if (PREUVE_GLOBAL_test_ctx.is_debugger_active)                                                             \
            {                                                                                                          \
                PREUVE__DEBUG_BREAK();                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    } while (0)

// Implements the `VERIFY_EQUAL_CSTR()` macro:
//
//      VERIFY_EQUAL_CSTR("Hi", "Hola");
//
#define PREUVE__IMPL_VERIFY_EQUAL_CSTR(STATEMENT, LEFT, RIGHT, TEST_PASS_IF_EQUAL)                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        Preuve_TestCase_t *PREUVE_current_test_case = PREUVE_GLOBAL_test_ctx.current_test_case;                        \
        PREUVE_current_test_case->result.verify_count += 1;                                                            \
                                                                                                                       \
        bool const         test_pass_when_the_same = !!(TEST_PASS_IF_EQUAL);                                           \
        Preuve_Str_t const PREUVE_left = preuve_str_from_cstr(LEFT);                                                   \
        Preuve_Str_t const PREUVE_right = preuve_str_from_cstr(RIGHT);                                                 \
                                                                                                                       \
        ptrdiff_t const PREUVE_first_mismatch = preuve_str_first_mismatch(PREUVE_left, PREUVE_right);                  \
        bool const      PREUVE_cstr_are_equal = PREUVE_first_mismatch < 0;                                             \
        bool const      PREUVE_test_has_failed = ((test_pass_when_the_same && !PREUVE_cstr_are_equal)                  \
                                                  || (!test_pass_when_the_same && PREUVE_cstr_are_equal));             \
        if (PREUVE_test_has_failed)                                                                                    \
        {                                                                                                              \
            if (PREUVE_current_test_case->result.failed_verify_count == 0)                                             \
            { /* We need to print the header before printing the details */                                            \
                preuve_print_test_case_result_header(PREUVE_GLOBAL_test_ctx.stream,                                    \
                                                     PREUVE__TEST_CASE_RESULT_FAIL,                                    \
                                                     PREUVE_current_test_case->test_suite_name,                        \
                                                     PREUVE_current_test_case->test_name,                              \
                                                     PREUVE_current_test_case->result.verify_count);                   \
            }                                                                                                          \
                                                                                                                       \
            Preuve_VerifyInfo_t PREUVE_info                                                                            \
                = PREUVE__INIT_VERIFY_INFO(STATEMENT, LEFT, ==, RIGHT, PREUVE_current_test_case);                      \
            if (test_pass_when_the_same)                                                                               \
            {                                                                                                          \
                preuve_print_verify_cstr_not_equal(PREUVE_GLOBAL_test_ctx.stream,                                      \
                                                   PREUVE_info,                                                        \
                                                   PREUVE_left,                                                        \
                                                   PREUVE_right,                                                       \
                                                   PREUVE_first_mismatch);                                             \
            }                                                                                                          \
            else                                                                                                       \
            {                                                                                                          \
                preuve_print_verify_simple_message(PREUVE_GLOBAL_test_ctx.stream,                                      \
                                                   PREUVE_info,                                                        \
                                                   PREUVE__STRL("Strings are identical."));                            \
            }                                                                                                          \
                                                                                                                       \
            PREUVE_current_test_case->result.failed_verify_count += 1;                                                 \
            if (PREUVE_GLOBAL_test_ctx.is_debugger_active)                                                             \
            {                                                                                                          \
                PREUVE__DEBUG_BREAK();                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    } while (0)

// Implements the `VERIFY_EQUAL_ARRAY()` macro:
//
//      int a[4] = {1, 2, 3, 4};
//      int b[4] = {1, 2, 3, 4};
//      VERIFY_EQUAL_ARRAY(count_of(a), a, count_of(b), b);
//
#define PREUVE__IMPL_VERIFY_EQUAL_ARRAY(STATEMENT, LEFT_LEN, LEFT, RIGHT_LEN, RIGHT, TEST_PASS_IF_EQUAL)               \
    do                                                                                                                 \
    {                                                                                                                  \
        Preuve_TestCase_t *const PREUVE_current_test_case = PREUVE_GLOBAL_test_ctx.current_test_case;                  \
        PREUVE_current_test_case->result.verify_count += 1;                                                            \
                                                                                                                       \
        bool const test_pass_when_the_same = !!(TEST_PASS_IF_EQUAL);                                                   \
        const PREUVE__TYPEOF(*(LEFT)) *PREUVE_left_eval_ptr = (LEFT);                                                  \
        const PREUVE__TYPEOF(*(RIGHT)) *PREUVE_right_eval_ptr = (RIGHT);                                               \
                                                                                                                       \
        ptrdiff_t const PREUVE_left_len = (ptrdiff_t)(LEFT_LEN);                                                       \
        ptrdiff_t const PREUVE_right_len = (ptrdiff_t)(RIGHT_LEN);                                                     \
                                                                                                                       \
        enum                                                                                                           \
        {                                                                                                              \
            PREUVE__ARRAY_IDENTICAL = 0,                                                                               \
            PREUVE__ARRAY_NULL,                                                                                        \
            PREUVE__ARRAY_NOT_IDENTICAL_LEN,                                                                           \
            PREUVE__ARRAY_NOT_IDENTICAL,                                                                               \
                                                                                                                       \
        } PREUVE_verify = PREUVE__ARRAY_IDENTICAL;                                                                     \
                                                                                                                       \
        ptrdiff_t PREUVE_array_idx = 0;                                                                                \
                                                                                                                       \
        /* Check if the verify has passed or failed */                                                                 \
        if ((NULL == PREUVE_left_eval_ptr) || (NULL == PREUVE_right_eval_ptr))                                         \
        {                                                                                                              \
            PREUVE_verify = PREUVE__ARRAY_NULL;                                                                        \
        }                                                                                                              \
        else if (PREUVE_left_len != PREUVE_right_len)                                                                  \
        {                                                                                                              \
            PREUVE_verify = PREUVE__ARRAY_NOT_IDENTICAL_LEN;                                                           \
        }                                                                                                              \
        else                                                                                                           \
        {                                                                                                              \
            for (PREUVE_array_idx = 0; PREUVE_array_idx < PREUVE_left_len; PREUVE_array_idx++)                         \
            {                                                                                                          \
                if (PREUVE_left_eval_ptr[PREUVE_array_idx] != PREUVE_right_eval_ptr[PREUVE_array_idx])                 \
                {                                                                                                      \
                    PREUVE_verify = PREUVE__ARRAY_NOT_IDENTICAL;                                                       \
                    break;                                                                                             \
                }                                                                                                      \
            }                                                                                                          \
            /*  Arrays are the same! */                                                                                \
        }                                                                                                              \
                                                                                                                       \
        bool const PREUVE_test_failed = ((PREUVE_verify == PREUVE__ARRAY_IDENTICAL) && !test_pass_when_the_same)       \
                                        || ((PREUVE_verify != PREUVE__ARRAY_IDENTICAL) && test_pass_when_the_same);    \
        if (PREUVE_test_failed)                                                                                        \
        {                                                                                                              \
            if (PREUVE_current_test_case->result.failed_verify_count == 0)                                             \
            {                                                                                                          \
                /* We need to print the header before printing the details */                                          \
                preuve_print_test_case_result_header(PREUVE_GLOBAL_test_ctx.stream,                                    \
                                                     PREUVE__TEST_CASE_RESULT_FAIL,                                    \
                                                     PREUVE_current_test_case->test_suite_name,                        \
                                                     PREUVE_current_test_case->test_name,                              \
                                                     PREUVE_current_test_case->result.verify_count);                   \
            }                                                                                                          \
                                                                                                                       \
            Preuve_VerifyInfo_t PREUVE_info                                                                            \
                = PREUVE__INIT_VERIFY_INFO(STATEMENT, LEFT, ==, RIGHT, PREUVE_current_test_case);                      \
            switch (PREUVE_verify)                                                                                     \
            {                                                                                                          \
            default:                                                                                                   \
            case PREUVE__ARRAY_IDENTICAL:                                                                              \
            {                                                                                                          \
                preuve_print_verify_simple_message(PREUVE_GLOBAL_test_ctx.stream,                                      \
                                                   PREUVE_info,                                                        \
                                                   PREUVE__STRL("Arrays are equal."));                                 \
                break;                                                                                                 \
            }                                                                                                          \
            case PREUVE__ARRAY_NULL:                                                                                   \
            {                                                                                                          \
                preuve_print_verify_memory_has_failed_null(PREUVE_GLOBAL_test_ctx.stream,                              \
                                                           PREUVE_info,                                                \
                                                           PREUVE_left_eval_ptr == NULL,                               \
                                                           PREUVE_right_eval_ptr == NULL);                             \
                break;                                                                                                 \
            }                                                                                                          \
            case PREUVE__ARRAY_NOT_IDENTICAL_LEN:                                                                      \
            {                                                                                                          \
                preuve_print_verify_memory_has_failed_length(PREUVE_GLOBAL_test_ctx.stream,                            \
                                                             PREUVE_info,                                              \
                                                             PREUVE_left_len,                                          \
                                                             PREUVE_right_len);                                        \
                break;                                                                                                 \
            }                                                                                                          \
            case PREUVE__ARRAY_NOT_IDENTICAL:                                                                          \
            {                                                                                                          \
                Preuve_AnyValue_t const PREUVE_left = PREUVE_ANY_VALUE((PREUVE_left_eval_ptr[PREUVE_array_idx]));      \
                Preuve_AnyValue_t const PREUVE_right = PREUVE_ANY_VALUE((PREUVE_right_eval_ptr[PREUVE_array_idx]));    \
                preuve_print_verify_memory_has_failed_values(PREUVE_GLOBAL_test_ctx.stream,                            \
                                                             PREUVE_info,                                              \
                                                             PREUVE_left,                                              \
                                                             PREUVE_right,                                             \
                                                             PREUVE_array_idx);                                        \
                break;                                                                                                 \
            }                                                                                                          \
            }                                                                                                          \
                                                                                                                       \
            PREUVE_current_test_case->result.failed_verify_count += 1;                                                 \
            if (PREUVE_GLOBAL_test_ctx.is_debugger_active)                                                             \
            {                                                                                                          \
                PREUVE__DEBUG_BREAK();                                                                                 \
            }                                                                                                          \
        }                                                                                                              \
    } while (0)

////////////
////////////
////////////
////////////
//////////// PREUVE Implementation
////////////
////////////
////////////
////////////

#ifdef PREUVE_IMPLEMENTATION

enum
{
    PREUVE__STDOUT_BUFFER_LEN = 1 << 10,
};

enum
{
    PREUVE_U32_MAX_WIDTH = sizeof("4294967296"),
    PREUVE_I32_MAX_WIDTH = sizeof("-2147483648"),
    PREUVE_U64_MAX_WIDTH = sizeof("18446744073709551616"),
    PREUVE_I64_MAX_WIDTH = sizeof("-9223372036854775808"),
    PREUVE_PTR_MAX_WIDTH = sizeof("0x") + (sizeof(uintptr_t) * 2),

    // Buffer size for snprintf("%f", <double>):
    //   1                  sign '-'
    //   DBL_MAX_10_EXP+1   integer digits (exponent 308 → 309 digits)
    //   1                  decimal point '.'
    //   6                  fractional digits (default precision)
    //   1                  null terminator '\0'
    //
    PREUVE_F64_MAX_WIDTH = (1 + (DBL_MAX_10_EXP + 1) + 1 + 6 + 1)
};

static ptrdiff_t preuve_cstr_length(char const *const cstr)
{
    return (NULL == cstr) ? 0 : (ptrdiff_t)strlen(cstr); //
}

Preuve_Str_t preuve_str_from_cstr(char const *const cstr)
{
    return (Preuve_Str_t){
        .ptr = (uint8_t *)cstr,
        .len = preuve_cstr_length(cstr),
    };
}

Preuve_Str_t preuve_str_take_head(Preuve_Str_t s, ptrdiff_t offset_from_the_start)
{
    if (s.len <= 0) return s;
    PREUVE__ASSERT(s.ptr);

    offset_from_the_start = PREUVE__CLAMP(offset_from_the_start, 0, s.len);
    return (Preuve_Str_t){
        .ptr = s.ptr,
        .len = offset_from_the_start,
    };
}

Preuve_Str_t preuve_str_drop_head(Preuve_Str_t s, ptrdiff_t offset_from_the_start)
{
    if (s.len <= 0) return s;
    PREUVE__ASSERT(s.ptr);

    offset_from_the_start = PREUVE__CLAMP(offset_from_the_start, 0, s.len);
    return (Preuve_Str_t){
        .ptr = &s.ptr[offset_from_the_start],
        .len = s.len - offset_from_the_start,
    };
}

Preuve_Str_t preuve_str_take_range(Preuve_Str_t s, ptrdiff_t start, ptrdiff_t len)
{
    if (s.len <= 0) return s;
    PREUVE__ASSERT(s.ptr);

    start = PREUVE__CLAMP(start, 0, s.len);
    len = PREUVE__CLAMP(len, 0, (s.len - start));

    return (Preuve_Str_t){
        .ptr = &s.ptr[start],
        .len = len,
    };
}

Preuve_PairStr_t preuve_str_cut(Preuve_Str_t str, ptrdiff_t count)
{
    PREUVE__ASSERT(str.ptr);

    count = PREUVE__CLAMP(count, 0, str.len);
    if (count <= 0)
    {
        return (Preuve_PairStr_t){
        .head =
            {
                .ptr = str.ptr,
                .len = 0,
            },
        .tail = {0},
    };
    }
    else
    {
        return (Preuve_PairStr_t){
        .head =
            {
                .ptr = str.ptr,
                .len = count,
            },
        .tail =
            {
                .ptr = &str.ptr[count],
                .len = str.len - count,
            },
    };
    }
}

bool preuve_str_equal(Preuve_Str_t a, Preuve_Str_t b)
{
    if ((a.ptr == NULL || b.ptr == NULL) || (a.len != b.len))
    {
        return false;
    }
    else
    {
        for (ptrdiff_t i = 0; i < a.len; i++)
        {
            if (a.ptr[i] != b.ptr[i])
            {
                return false;
            }
        }
        return true;
    }
}

ptrdiff_t preuve_str_first_mismatch(Preuve_Str_t a, Preuve_Str_t b)
{
    if ((a.ptr == NULL || b.ptr == NULL))
    {
        return 0;
    }
    else
    {
        ptrdiff_t len = PREUVE__MIN(a.len, b.len);
        for (ptrdiff_t i = 0; i < len; i++)
        {
            if (a.ptr[i] != b.ptr[i])
            {
                return i;
            }
        }
        if (a.len != b.len)
        {
            return len; // String head are identical, but one is bigger.
        }
        return -1; // Is equal
    }
}

Preuve_StrBuffer_t preuve_build_args(Preuve_StrBuffer_t buffer, int argc, char *argv[])
{
    PREUVE__ASSERT(buffer.ptr);
    PREUVE__ASSERT(argc >= 1);
    PREUVE__ASSERT(argv);

    for (int32_t i = 0; (i < argc && i < buffer.len); i++)
    {
        // Because the string in `argv` are allocated before the `main()` is called,
        // we can treat them as if they had a "static" lifetime duration.
        // Therefore, we can just copy their pointers.
        char *arg_cstr = argv[i];
        buffer.ptr[i].ptr = (uint8_t *)arg_cstr;
        buffer.ptr[i].len = (ptrdiff_t)strlen(arg_cstr);
    }
    return buffer;
}

// Asigning colors to preuve.h functionality
Preuve_Str_t preuve_color_get(Preuve_ColorFn_t color)
{
    switch (color)
    {
    case PREUVE__COLOR_FN_RESET: return PREUVE__STRL(PREUVE__COLOR_LIT_RESET);
    case PREUVE__COLOR_FN_LEFT: return PREUVE__STRL(PREUVE__COLOR_LIT_CYN);
    case PREUVE__COLOR_FN_RIGHT: return PREUVE__STRL(PREUVE__COLOR_LIT_MAG);
    case PREUVE__COLOR_FN_PASSED: return PREUVE__STRL(PREUVE__COLOR_LIT_GRN);
    case PREUVE__COLOR_FN_FAILED: return PREUVE__STRL(PREUVE__COLOR_LIT_RED);
    case PREUVE__COLOR_FN_SKIPPED: return PREUVE__STRL(PREUVE__COLOR_LIT_YEL);
    case PREUVE__COLOR_FN_PALE: return PREUVE__STRL(PREUVE__COLOR_LIT_DIM_WHITE);
    default: PREUVE__ASSERT(0);
    }
    return PREUVE__STRL("");
}

void preuve_print_char(Preuve_OutStream_t *stream, char value, ptrdiff_t const repeat)
{
    for (ptrdiff_t _ = 0; _ < repeat; _++)
    {
        preuve_print_u8(stream, (uint8_t)value);
    }
}

void preuve_print_u8(Preuve_OutStream_t *stream, uint8_t value)
{
    PREUVE__ASSERT(stream);

    if (stream->end == stream->buffer.len)
    {
        stream->flush(stream);
    }

    stream->buffer.ptr[stream->end] = value;
    stream->end += 1;
}

void preuve_print_str(Preuve_OutStream_t *stream, Preuve_Str_t str)
{
    PREUVE__ASSERT(stream);

    while (str.len > 0)
    {
        ptrdiff_t const  available = stream->buffer.len - stream->end;
        Preuve_PairStr_t sections = preuve_str_cut(str, available);

        memcpy(&stream->buffer.ptr[stream->end], sections.head.ptr, (size_t)sections.head.len);
        stream->end += sections.head.len;

        str = sections.tail;
        if (stream->end == stream->buffer.len)
        {
            stream->flush(stream);
        }
    }
}

void preuve_print_colored_str(Preuve_OutStream_t *stream, Preuve_ColorFn_t color, Preuve_Str_t str)
{
    // Only print color if we print to the console
    if (stream->is_console) preuve_print_str(stream, preuve_color_get(color));
    preuve_print_str(stream, str);
    if (stream->is_console) preuve_print_str(stream, preuve_color_get(PREUVE__COLOR_FN_RESET));
}

Preuve_Str_t preuve_i32_to_str(Preuve_Str_t buffer, int32_t const number)
{
    PREUVE__ASSERT(buffer.ptr != NULL);
    PREUVE__ASSERT(buffer.len >= PREUVE_I32_MAX_WIDTH);

    // NOTE: we implement our own version for the fun of it.

    bool const is_negative = number < 0;
    uint32_t   num = is_negative ? (uint32_t)(-number) : (uint32_t)number;

    ptrdiff_t end_index_cursor = buffer.len - 1;
    while (end_index_cursor > 0)
    {
        uint8_t rem = (uint8_t)(num % 10);
        num /= 10;
        buffer.ptr[end_index_cursor] = rem + '0';

        if (num == 0) break; //< We are done
        end_index_cursor--;
    }

    if (is_negative)
    {
        end_index_cursor--;
        buffer.ptr[end_index_cursor] = '-';
    }

    return (Preuve_Str_t){
        .ptr = &buffer.ptr[end_index_cursor],
        .len = buffer.len - end_index_cursor,
    };
}

Preuve_Str_t preuve_ptr_to_str(Preuve_Str_t buffer, void *ptr)
{
    PREUVE__ASSERT(buffer.ptr != NULL);
    PREUVE__ASSERT(buffer.len >= PREUVE_PTR_MAX_WIDTH);

    int n = snprintf((char *)buffer.ptr, (size_t)buffer.len, "%p", ptr);
    if (n >= 0 && n < buffer.len)
    {
        return preuve_str_cut(buffer, n).head;
    }
    else
    {
        return PREUVE__STRL("<pointer conversion error>");
    }
}

Preuve_Str_t preuve_float_to_str(Preuve_Str_t buffer, double value)
{
    PREUVE__ASSERT(buffer.ptr != NULL);
    PREUVE__ASSERT(buffer.len >= PREUVE_F64_MAX_WIDTH);

    int n = snprintf((char *)buffer.ptr, (size_t)buffer.len, "%f", value);
    if (n >= 0 && n < buffer.len)
    {
        return preuve_str_cut(buffer, n).head;
    }
    else
    {
        return PREUVE__STRL("<float conversion error>");
    }
}

Preuve_Str_t preuve_i64_to_str(Preuve_Str_t buffer, int64_t value)
{
    PREUVE__ASSERT(buffer.ptr != NULL);
    PREUVE__ASSERT(buffer.len >= PREUVE_I64_MAX_WIDTH);

    int n = snprintf((char *)buffer.ptr, (size_t)buffer.len, "%" PRId64, value);
    if (n >= 0 && n < buffer.len)
    {
        return preuve_str_cut(buffer, n).head;
    }
    else
    {
        return PREUVE__STRL("<float conversion error>");
    }
}

Preuve_Str_t preuve_u64_to_str(Preuve_Str_t buffer, uint64_t value)
{
    PREUVE__ASSERT(buffer.ptr != NULL);
    PREUVE__ASSERT(buffer.len >= PREUVE_U64_MAX_WIDTH);

    int n = snprintf((char *)buffer.ptr, (size_t)buffer.len, "%" PRIu64, value);
    if (n >= 0 && n < buffer.len)
    {
        return preuve_str_cut(buffer, n).head;
    }
    else
    {
        return PREUVE__STRL("<u64 conversion error>");
    }
}

void preuve_print_i32_as_str(Preuve_OutStream_t *stream, int32_t number)
{
    uint8_t      mem[PREUVE_I32_MAX_WIDTH] = {0};
    Preuve_Str_t buffer = {.ptr = mem, .len = PREUVE__COUNT_OF(mem)};

    Preuve_Str_t str = preuve_i32_to_str(buffer, number);
    preuve_print_str(stream, str);
}

void preuve_print_i64_as_str(Preuve_OutStream_t *stream, int64_t number)
{
    uint8_t      mem[PREUVE_I64_MAX_WIDTH] = {0};
    Preuve_Str_t buffer = {.ptr = mem, .len = PREUVE__COUNT_OF(mem)};

    Preuve_Str_t str = preuve_i64_to_str(buffer, number);
    preuve_print_str(stream, str);
}

void preuve_print_u64_as_str(Preuve_OutStream_t *stream, uint64_t number)
{
    uint8_t      mem[PREUVE_U64_MAX_WIDTH] = {0};
    Preuve_Str_t buffer = {.ptr = mem, .len = PREUVE__COUNT_OF(mem)};

    Preuve_Str_t str = preuve_u64_to_str(buffer, number);
    preuve_print_str(stream, str);
}

void preuve_print_ptr_as_str(Preuve_OutStream_t *stream, void *ptr)
{
    uint8_t      mem[PREUVE_PTR_MAX_WIDTH] = {0};
    Preuve_Str_t buffer = {.ptr = mem, .len = PREUVE__COUNT_OF(mem)};

    if (ptr == NULL)
    {
        preuve_print_str(stream, PREUVE__STRL("NULL"));
    }
    else
    {
        Preuve_Str_t str = preuve_ptr_to_str(buffer, ptr);
        preuve_print_str(stream, str);
    }
}

void preuve_print_f64_as_str(Preuve_OutStream_t *stream, double value)
{
    uint8_t      mem[PREUVE_F64_MAX_WIDTH] = {0};
    Preuve_Str_t buffer = {.ptr = mem, .len = PREUVE__COUNT_OF(mem)};

    Preuve_Str_t str = preuve_float_to_str(buffer, value);
    preuve_print_str(stream, str);
}

void preuve_print_bool_as_str(Preuve_OutStream_t *stream, bool value)
{
    Preuve_Str_t str = (value) ? PREUVE__STRL("true") : PREUVE__STRL("false");
    preuve_print_str(stream, str);
}

// "as_str" here implies that if we receive '\n', we want to print 4 characters.
void preuve_print_char_as_str(Preuve_OutStream_t *stream, char value)
{
    switch (value)
    {
    case '\n': preuve_print_str(stream, PREUVE__STRL("'\\n'")); break;
    case '\t': preuve_print_str(stream, PREUVE__STRL("'\\t'")); break;
    case '\r': preuve_print_str(stream, PREUVE__STRL("'\\r'")); break;
    case '\b': preuve_print_str(stream, PREUVE__STRL("'\\b'")); break;
    case '\f': preuve_print_str(stream, PREUVE__STRL("'\\f'")); break;
    case '\v': preuve_print_str(stream, PREUVE__STRL("'\\v'")); break;
    case '\\': preuve_print_str(stream, PREUVE__STRL("'\\\\'")); break;
    case '\'': preuve_print_str(stream, PREUVE__STRL("'\\''")); break;
    case '\0': preuve_print_str(stream, PREUVE__STRL("'\\0'")); break;
    default:
    {
        if (isprint((int)value))
        {
            preuve_print_char(stream, '\'', 1);
            preuve_print_char(stream, value, 1);
            preuve_print_char(stream, '\'', 1);
        }
        else
        {
            preuve_print_char(stream, '\'', 1);
            preuve_print_char(stream, '\'', 1);
            preuve_print_char(stream, ' ', 1);
            preuve_print_char(stream, '(', 1);
            preuve_print_i32_as_str(stream, (uint8_t)value);
            preuve_print_char(stream, ')', 1);
        }
        break;
    }
    }
}

void preuve_print_any(Preuve_OutStream_t *stream, Preuve_AnyValue_t const any_value)
{
    switch (any_value.type)
    { // clang-format off
    case PREUVE__TYPE_BOOL:           preuve_print_bool_as_str(stream, any_value.as.a_bool);                  break;
    case PREUVE__TYPE_CHAR:           preuve_print_char_as_str(stream, any_value.as.a_char);                  break;
    case PREUVE__TYPE_SCHAR:          preuve_print_char_as_str(stream, any_value.as.a_schar);                 break;
    case PREUVE__TYPE_UCHAR:          preuve_print_char_as_str(stream, (char)any_value.as.a_uchar);           break;
    case PREUVE__TYPE_SHORT:          preuve_print_i64_as_str(stream,  any_value.as.a_short);                 break;
    case PREUVE__TYPE_USHORT:         preuve_print_u64_as_str(stream,  any_value.as.a_ushort);                break;
    case PREUVE__TYPE_INT:            preuve_print_i64_as_str(stream,  any_value.as.a_int);                   break;
    case PREUVE__TYPE_UINT:           preuve_print_u64_as_str(stream,  any_value.as.a_uint);                  break;
    case PREUVE__TYPE_LONG:           preuve_print_i64_as_str(stream,  any_value.as.a_long);                  break;
    case PREUVE__TYPE_ULONG:          preuve_print_u64_as_str(stream,  any_value.as.a_ulong);                 break;
    case PREUVE__TYPE_LONG_LONG:      preuve_print_i64_as_str(stream,  any_value.as.a_llong);                 break;
    case PREUVE__TYPE_ULONG_LONG:     preuve_print_u64_as_str(stream,  any_value.as.a_ullong);                break;
    case PREUVE__TYPE_FLOAT:          preuve_print_f64_as_str(stream,  (double)any_value.as.a_float);         break;
    case PREUVE__TYPE_DOUBLE:         preuve_print_f64_as_str(stream,  any_value.as.a_double);                break;
    case PREUVE__TYPE_PTR_VOID:       preuve_print_ptr_as_str(stream,  any_value.as.a_ptr_void);              break;
    case PREUVE__TYPE_CONST_PTR_VOID: preuve_print_ptr_as_str(stream,  (void*)any_value.as.a_const_ptr_void); break;
    default:                          preuve_print_str(stream,         PREUVE__STRL("Unknown type"));         break;
    } // clang-format on
}

void preuve_print_colored_any(Preuve_OutStream_t *stream, Preuve_ColorFn_t color, Preuve_AnyValue_t const any_value)
{
    // Only print color if we print to the console
    if (stream->is_console) preuve_print_str(stream, preuve_color_get(color));
    preuve_print_any(stream, any_value);
    if (stream->is_console) preuve_print_str(stream, preuve_color_get(PREUVE__COLOR_FN_RESET));
}

void preuve_print_test_suite_header(Preuve_OutStream_t *stream, ptrdiff_t const test_case_count, ptrdiff_t files_count)
{
    // We want to print:
    //
    // "Starting 14 tests across 3 files"
    // "──────────────────────────────────────────────────────────────"
    //
    Preuve_Str_t spacer = PREUVE__STRL("──────────────────────────────────────────────────────────────\n");
    preuve_print_char(stream, '\n', 1);
    preuve_print_str(stream, PREUVE__STRL("Starting "));
    preuve_print_i32_as_str(stream, (int32_t)test_case_count);
    preuve_print_str(stream, (test_case_count > 1) ? PREUVE__STRL(" tests") : PREUVE__STRL(" test"));
    preuve_print_str(stream, PREUVE__STRL(" across "));
    preuve_print_i32_as_str(stream, (int32_t)files_count);
    preuve_print_str(stream, (files_count > 1) ? PREUVE__STRL(" files") : PREUVE__STRL(" file"));
    preuve_print_char(stream, '.', 1);
    preuve_print_char(stream, '\n', 1);
    preuve_print_str(stream, spacer);
    preuve_print_char(stream, '\n', 1);
}

void preuve_print_test_filename(Preuve_OutStream_t *stream, Preuve_Str_t const file_under_test)
{
    // We want to print:
    //
    // "main.c:"
    //
    preuve_print_str(stream, file_under_test);
    preuve_print_str(stream, PREUVE__STRL(":\n"));
}

void preuve_print_test_case_result_header(Preuve_OutStream_t     *stream,
                                          Preuve_TestCaseResult_t result,
                                          Preuve_Str_t            test_suite_name,
                                          Preuve_Str_t            test_case_name,
                                          int64_t                 verify_statement_count)
{

    Preuve_Str_t tab = PREUVE__STRL(" ");

    // We want to print:
    //
    // "    🗸 suite_name::no_capture_settings (3 verifies)"
    //
    preuve_print_str(stream, tab);
    switch (result)
    {
    case PREUVE__TEST_CASE_RESULT_PASS:
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_PASSED, PREUVE__STRL("🗸"));
        break;
    case PREUVE__TEST_CASE_RESULT_SKIP:
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_SKIPPED, PREUVE__STRL("↷"));
        break;
    case PREUVE__TEST_CASE_RESULT_FAIL:
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_FAILED, PREUVE__STRL("𐄂"));
        break;
    }
    preuve_print_str(stream, PREUVE__STRL(" "));
    test_suite_name = (test_suite_name.len > 0) ? test_suite_name : PREUVE__STRL("<Unnamed test suite>");
    preuve_print_str(stream, test_suite_name);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("::"));
    test_case_name = (test_case_name.len > 0) ? test_case_name : PREUVE__STRL("<Unnamed test case>");
    preuve_print_str(stream, test_case_name);

    switch (result)
    {
    case PREUVE__TEST_CASE_RESULT_PASS:
    {
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL(" ("));
        preuve_print_colored_any(stream, PREUVE__COLOR_FN_PALE, PREUVE_ANY_VALUE(verify_statement_count));
        preuve_print_colored_str(stream,
                                 PREUVE__COLOR_FN_PALE,
                                 verify_statement_count > 1 ? PREUVE__STRL(" verifies)") : PREUVE__STRL(" verify)"));
        break;
    }
    case PREUVE__TEST_CASE_RESULT_SKIP:
    {
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL(" (skipped)"));
        break;
    }
    case PREUVE__TEST_CASE_RESULT_FAIL:
    {
        // We're about to print details, so let's add an additional EOL
        preuve_print_char(stream, '\n', 1);
        break;
    }
    }
    preuve_print_char(stream, '\n', 1);
}

void preuve_print_tests_summary(Preuve_OutStream_t *stream, Preuve_Summary_t const summary)
{
    // We want to print:
    //
    // "──────────────────────────────────────────────────────────────"
    // "Summary: 14 tests run with 14 passed, 2 failed, 177 skipped."
    //
    Preuve_Str_t big_line = PREUVE__STRL("──────────────────────────────────────────────────────────────\n");
    preuve_print_char(stream, '\n', 1);
    preuve_print_str(stream, big_line);
    preuve_print_str(stream, PREUVE__STRL("Summary: "));
    preuve_print_i32_as_str(stream, summary.tests_run);
    preuve_print_str(stream, PREUVE__STRL(" tests run with "));

    preuve_print_colored_any(stream, PREUVE__COLOR_FN_PASSED, PREUVE_ANY_VALUE(summary.tests_passed));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PASSED, PREUVE__STRL(" passed"));
    preuve_print_str(stream, PREUVE__STRL(", "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_FAILED, PREUVE_ANY_VALUE(summary.tests_failed));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_FAILED, PREUVE__STRL(" failed"));
    preuve_print_str(stream, PREUVE__STRL(", "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_SKIPPED, PREUVE_ANY_VALUE(summary.tests_skipped));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_SKIPPED, PREUVE__STRL(" skipped"));
    preuve_print_char(stream, '.', 1);
    preuve_print_char(stream, '\n', 2);
}

void preuve_print_verify_failed_header(Preuve_OutStream_t *stream, Preuve_VerifyInfo_t info, Preuve_Str_t tab)
{
    // We want to print
    //
    // "      VERIFY_EQUAL(a, 12)"
    //
    preuve_print_str(stream, tab);
    preuve_print_str(stream, info.verify_statement);
    preuve_print_char(stream, '(', 1);

    // Something an input can be too big, so we truncate it.                  truncate
    //                                                                        v
    //      PREUVE_VERIFY_EQUAL_CSTR(mozart, "Born in Salzburg, Mozart quick[...]")
    //
    enum
    {
        TRUNCATE_SIZE = 40
    };

    preuve_print_colored_str(stream, PREUVE__COLOR_FN_LEFT, preuve_str_take_head(info.verify_left, TRUNCATE_SIZE));
    if (info.verify_left.len > TRUNCATE_SIZE)
    {
        preuve_print_str(stream, PREUVE__STRL("[...]"));
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_LEFT, PREUVE__STRL("\""));
    }

    preuve_print_str(stream, PREUVE__STRL(", "));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_RIGHT, preuve_str_take_head(info.verify_right, TRUNCATE_SIZE));
    if (info.verify_right.len > TRUNCATE_SIZE)
    {
        preuve_print_str(stream, PREUVE__STRL("[...]"));
        preuve_print_colored_str(stream, PREUVE__COLOR_FN_RIGHT, PREUVE__STRL("\""));
    }
    preuve_print_char(stream, ')', 1);

    preuve_print_char(stream, '\n', 2);
}

void preuve_print_verify_failed_footer(Preuve_OutStream_t *stream, Preuve_VerifyInfo_t info, Preuve_Str_t tab)
{

    // We want to print
    //
    //      "      "
    //      "      At main.c:12"
    //      "      "
    //      "      ─────"
    //
    preuve_print_char(stream, '\n', 1);
    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("At "));
    preuve_print_str(stream, info.file_name);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL(":"));
    preuve_print_i32_as_str(stream, info.line_number);
    preuve_print_char(stream, '\n', 2);

    preuve_print_str(stream, tab);
    preuve_print_str(stream, PREUVE__STRL("-------"));
    preuve_print_char(stream, '\n', 2);
}

void preuve_print_verify_failed(Preuve_OutStream_t *stream,
                                Preuve_VerifyInfo_t info,
                                Preuve_AnyValue_t   left,
                                Preuve_AnyValue_t   right)
{
    Preuve_Str_t tab = PREUVE__STRL("   ");

    // We want to print
    // "      "
    // "      VERIFY_EQUAL(a, 12);"
    // "      "
    // "      Left was:   23"
    // "      Right was:  12"
    // "      "
    // "      At main.c:12"
    // "      "
    // "      ─────"
    preuve_print_verify_failed_header(stream, info, tab);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Left was:  "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_LEFT, left);
    preuve_print_char(stream, '\n', 1);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Right was: "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_RIGHT, right);
    preuve_print_char(stream, '\n', 1);

    preuve_print_verify_failed_footer(stream, info, tab);
}

void preuve_print_verify_memory_has_failed_null(Preuve_OutStream_t *stream,
                                                Preuve_VerifyInfo_t info,
                                                bool                left_is_null,
                                                bool                right_is_null)
{
    Preuve_Str_t tab = PREUVE__STRL("   ");

    // We want to print
    // "      "
    // "      VERIFY_EQUAL_ARRAY(COUNT_OF(arr), arr, 0, NULL);"
    // "      "
    // "      Left was not NULL"
    // "      Right was NULL"
    // "      "
    // "      At main.c:12"
    // "      "
    // "      ─────"
    preuve_print_verify_failed_header(stream, info, tab);

    Preuve_Str_t left = left_is_null ? PREUVE__STRL("NULL") : PREUVE__STRL("not NULL");
    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Left was:  "));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_LEFT, left);
    preuve_print_char(stream, '\n', 1);

    Preuve_Str_t right = right_is_null ? PREUVE__STRL("NULL") : PREUVE__STRL("not NULL");
    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Right was: "));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_RIGHT, right);
    preuve_print_char(stream, '\n', 1);

    preuve_print_verify_failed_footer(stream, info, tab);
}

void preuve_print_verify_memory_has_failed_length(Preuve_OutStream_t *stream,
                                                  Preuve_VerifyInfo_t info,
                                                  ptrdiff_t           left_len,
                                                  ptrdiff_t           right_len)
{
    Preuve_Str_t tab = PREUVE__STRL("   ");

    // We want to print
    // "      "
    // "      VERIFY_EQUAL_ARRAY(COUNT_OF(arr), arr, 0, NULL)"
    // "      "
    // "      Left length was:  34"
    // "      Right length was:  0"
    // "      "
    // "      At main.c:12"
    // "      "
    // "      ─────"
    preuve_print_verify_failed_header(stream, info, tab);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Left length was:  "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_LEFT, PREUVE_ANY_VALUE(left_len));
    preuve_print_char(stream, '\n', 1);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Right length was: "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_RIGHT, PREUVE_ANY_VALUE(right_len));
    preuve_print_char(stream, '\n', 1);

    preuve_print_verify_failed_footer(stream, info, tab);
}

void preuve_print_verify_memory_has_failed_values(Preuve_OutStream_t *stream,
                                                  Preuve_VerifyInfo_t info,
                                                  Preuve_AnyValue_t   left,
                                                  Preuve_AnyValue_t   right,
                                                  ptrdiff_t           index_where_values_are_nonequal)
{

    Preuve_Str_t tab = PREUVE__STRL("   ");

    // We want to print
    // "      "
    // "      VERIFY_EQUAL_ARRAY(COUNT_OF(a), a, COUNT_OF(b), b);"
    // "      "
    // "      Left was:  [8] = 42"
    // "      Right was: [8] = 43"
    // "      "
    // "      At main.c:12"
    // "      "
    // "      ─────"
    preuve_print_verify_failed_header(stream, info, tab);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Left was:  ["));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_LEFT, PREUVE_ANY_VALUE(index_where_values_are_nonequal));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("] = "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_LEFT, left);
    preuve_print_char(stream, '\n', 1);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Right was: ["));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_RIGHT, PREUVE_ANY_VALUE(index_where_values_are_nonequal));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("] = "));
    preuve_print_colored_any(stream, PREUVE__COLOR_FN_RIGHT, right);
    preuve_print_char(stream, '\n', 1);

    preuve_print_verify_failed_footer(stream, info, tab);
}

void preuve_print_verify_simple_message(Preuve_OutStream_t *stream, Preuve_VerifyInfo_t info, Preuve_Str_t msg)
{
    Preuve_Str_t tab = PREUVE__STRL("   ");

    // We want to print
    //
    //        VERIFY_NOT_EQUAL_CSTR(msg1, msg2);
    //
    //        <msg>
    //
    //        At main.c:12
    //
    //        ─────
    //
    preuve_print_verify_failed_header(stream, info, tab);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, msg);
    preuve_print_char(stream, '\n', 1);

    preuve_print_verify_failed_footer(stream, info, tab);
}

void preuve_print_verify_cstr_not_equal(Preuve_OutStream_t *stream,
                                        Preuve_VerifyInfo_t info,
                                        Preuve_Str_t        left,
                                        Preuve_Str_t        right,
                                        ptrdiff_t           mismatch_index)
{
    Preuve_Str_t tab = PREUVE__STRL("   ");

    // We want to print
    //
    //        VERIFY_EQUAL_CSTR(msg1, msg2);
    //
    //                       v
    //        Left was:  "Bonjour"
    //        Right was: "Bonne journée"
    //
    //        At main.c:12
    //
    //        ─────
    //
    preuve_print_verify_failed_header(stream, info, tab);

    // Trim the string so it fits.
    ptrdiff_t const offset = 20;
    Preuve_Str_t    range_left = preuve_str_take_range(left, (mismatch_index - offset), (2 * offset));
    Preuve_Str_t    range_right = preuve_str_take_range(right, (mismatch_index - offset), (2 * offset));

    Preuve_Str_t prefix = (mismatch_index > offset) ? PREUVE__STRL("[...]") : PREUVE__STRL("");
    Preuve_Str_t postfix_left = (mismatch_index + offset) < left.len ? PREUVE__STRL("[...]") : PREUVE__STRL("");
    Preuve_Str_t postfix_right = (mismatch_index + offset) < right.len ? PREUVE__STRL("[...]") : PREUVE__STRL("");

    Preuve_Str_t left_was = PREUVE__STRL("Left was:  ");
    ptrdiff_t    left_padding = 1 + left_was.len + PREUVE__MIN(mismatch_index, offset) + prefix.len;

    Preuve_Str_t char_index_msg = PREUVE__STRL("mismatch at ");
    preuve_print_str(stream, tab);
    preuve_print_char(stream, ' ', left_padding - char_index_msg.len);
    preuve_print_str(stream, char_index_msg);
    preuve_print_i64_as_str(stream, mismatch_index);
    preuve_print_char(stream, '\n', 1);
    preuve_print_str(stream, tab);
    preuve_print_char(stream, ' ', left_padding);
    preuve_print_char(stream, 'v', 1);
    preuve_print_char(stream, '\n', 1);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, left_was);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("\""));
    preuve_print_str(stream, prefix);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_LEFT, range_left);
    preuve_print_str(stream, postfix_left);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("\""));
    preuve_print_char(stream, '\n', 1);

    preuve_print_str(stream, tab);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("Right was: "));
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("\""));
    preuve_print_str(stream, prefix);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_RIGHT, range_right);
    preuve_print_str(stream, postfix_right);
    preuve_print_colored_str(stream, PREUVE__COLOR_FN_PALE, PREUVE__STRL("\""));
    preuve_print_char(stream, '\n', 1);

    preuve_print_verify_failed_footer(stream, info, tab);
}

ptrdiff_t preuve_count_file(Preuve_TestCaseList_t test_cases)
{
    ptrdiff_t    count = 0;
    Preuve_Str_t previous_file_name = {0};

    // The count function assume that the list is sorted.
    for (Preuve_TestCase_t *test_case = test_cases.head.next; test_case != NULL; test_case = test_case->next)
    {
        if (!preuve_str_equal(previous_file_name, test_case->file_name))
        {
            count += 1;
        }
        previous_file_name = test_case->file_name;
    }
    return count;
}

void preuve_test_case_list_add(Preuve_TestCaseList_t *list, Preuve_TestCase_t *this_test_case)
{
    PREUVE__ASSERT(this_test_case);

    //      Head        Node        Node
    //    [ next ] -> [ next ] -> [ next ] -> NULL
    //    [ last ] ------------------^

    if (NULL == list->last)
    {
        // The list does not have any node
        list->last = &list->head;
    }

    // Add a new node (test case) at the end of the list.
    this_test_case->next = NULL;
    list->last->next = this_test_case;
    list->last = this_test_case;
    list->count += 1;
}

Preuve_Summary_t preuve_run_all_tests(Preuve_OutStream_t *stream, Preuve_TestCaseList_t test_cases_list)
{
    Preuve_Summary_t summary = {0};

    ptrdiff_t files_count = preuve_count_file(test_cases_list);
    preuve_print_test_suite_header(stream, test_cases_list.count, files_count);

    for (Preuve_TestCase_t *test_case = test_cases_list.head.next; test_case != NULL; test_case = test_case->next)
    {
        PREUVE_GLOBAL_test_ctx.current_test_case = test_case;
        PREUVE__ASSERT(test_case->test_function);

        if (!test_case->should_skip)
        {
            // We flush before executing the function because in case the function is slow,
            // we want the user to understand that there's a test going on.
            stream->flush(stream);

            test_case->test_function();
        }

        // Update stats
        if (test_case->result.failed_verify_count > 0)
        {
            summary.tests_failed += 1;
            // The results have already been printed.
        }
        else if (test_case->should_skip)
        {
            summary.tests_skipped += 1;
            Preuve_TestCaseResult_t result = PREUVE__TEST_CASE_RESULT_SKIP;
            preuve_print_test_case_result_header(stream,
                                                 result,
                                                 test_case->test_suite_name,
                                                 test_case->test_name,
                                                 test_case->result.verify_count);
        }
        else
        {
            summary.tests_passed += 1;
            Preuve_TestCaseResult_t result = PREUVE__TEST_CASE_RESULT_PASS;
            preuve_print_test_case_result_header(stream,
                                                 result,
                                                 test_case->test_suite_name,
                                                 test_case->test_name,
                                                 test_case->result.verify_count);
        }
        summary.tests_run += 1;
    }

    preuve_print_tests_summary(stream, summary);
    return summary;
}

#if defined(PREUVE__ON_WINDOWS)
// clang-format off

// NOTE:
// On windows, compilers automatically link windows library.
// To have access to those library, it's typical to use `windows.h`.
// The problem is --in typical microsoft fashion-- this header file is very
// bloated.
//
// We instead use the `W32(T)` tricks to have access to the windows library.
// Thanks to Christopher Wellons[1] for teaching me about this.
// [1] https://github.com/skeeto
//
#define PREUVE__W32(T) __declspec(dllimport) T __stdcall

PREUVE__W32(ptrdiff_t)  GetStdHandle(int32_t);
PREUVE__W32(int)        WriteConsoleW(ptrdiff_t, uint16_t *, int32_t, int32_t *, size_t);
PREUVE__W32(int)        MultiByteToWideChar(uint32_t, int32_t, char *, int32_t, uint16_t *, int32_t);
PREUVE__W32(bool)       IsDebuggerPresent(void);
PREUVE__W32(bool)       WriteFile(ptrdiff_t, uint8_t *, int32_t, int32_t *, ptrdiff_t);
PREUVE__W32(bool)       GetConsoleMode(ptrdiff_t, int32_t *);

enum
{
    CP_UTF8 = 65001,
    STD_OUTPUT_HANDLE = -11,
};
// clang-format on

// String slice for utf-16
typedef struct
{
    uint16_t *ptr;
    ptrdiff_t len;
} Preuve_Str16_t;

typedef struct
{
    Preuve_Str16_t buffer16;
    ptrdiff_t      handle_stdout;
} Preuve_OsContextWindows_t;

Preuve_PairStr_t preuve_str_cut_valid_utf8(Preuve_Str_t in)
{
    // UTF-8 - Self synchronizing scheme
    //
    // length byte[0]  byte[1]  byte[2]  byte[3]
    //
    // 1      0xxxxxxx
    // 2      110xxxxx 10xxxxxx
    // 3      1110xxxx 10xxxxxx 10xxxxxx
    // 4      11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
    //
    uint8_t   leading_byte = 0;
    ptrdiff_t i = 0;
    for (; (i < 3 && i < in.len); i++)
    {
        ptrdiff_t byte_index = (in.len - 1) - i;
        uint8_t   byte = in.ptr[byte_index];
        if ((byte & 0xC0) == 0x80) //< byte == 10xxxxxx
        {
            continue; //< This is a continuation byte, let's go further back
        }
        else
        {
            leading_byte = byte;
            break;
        }
    }

    // If we found a lead byte, check if we have enough continuation bytes
    ptrdiff_t needed = 0;
    switch (leading_byte & 0xF0)
    {
    // 1 byte cp
    default: needed = 0; break;   // 1-byte seq (0xxxxxxx)
    case 0xC0:                    // FALLTHROUGH
    case 0xD0: needed = 1; break; // 2-byte seq (110xxxxx)
    case 0xE0: needed = 2; break; // 3-byte seq (1110xxxx)
    case 0xF0: needed = 3; break; // 4-byte seq (11110xxx)
    }

    ptrdiff_t missing = needed - i;
    if (missing > 0)
    {
        return preuve_str_cut(in, in.len - i - 1);
    }
    else
    {
        return preuve_str_cut(in, in.len); //< No leftovers: take everything
    }
}

bool preuve_os_is_debugger_active(void)
{
    return IsDebuggerPresent() != 0; //
}

void preuve_os_stdout_flush(Preuve_OutStream_t *stream)
{
    PREUVE__ASSERT(stream);
    Preuve_Str_t to_flush = {.ptr = stream->buffer.ptr, .len = stream->end};

    // By default, the windows CRT does not support utf-8 string.
    // Therefore we need to first convert our utf-8 string to windows native
    // utf-16.
    Preuve_OsContextWindows_t *windows_context = (Preuve_OsContextWindows_t *)stream->os_context;

    PREUVE__ASSERT(windows_context != NULL);
    PREUVE__ASSERT(windows_context->handle_stdout != 0);
    PREUVE__ASSERT(stream->buffer.len <= windows_context->buffer16.len);

    if (stream->is_console)
    {
        // We want to convert utf-8 string to windows native utf-16
        // Because `Preuve_OutStream_t` buffering & flushing is unaware of encoding,
        // it's possible that at the end of the buffer we have an incomplete sequence
        // (e.g. the start of a 4 bytes emoji codepoint).
        //
        // Therefore, if the buffer ends with an incomplete sequence, we simply reduce
        // the length we pass to MultiByteToWideChar and keep the leftovers for the
        // next flush.
        Preuve_PairStr_t sections = preuve_str_cut_valid_utf8(to_flush);

        Preuve_Str_t valid_utf8 = sections.head; //< contains valid utf8 data
        Preuve_Str_t leftovers = sections.tail;  //< might contains an incomplete utf8 sequence
        {
            int32_t const flag = 0;
            int           n16 = MultiByteToWideChar(CP_UTF8,
                                                    flag,
                                                    (char *)valid_utf8.ptr,
                                                    (int32_t)valid_utf8.len,
                                                    windows_context->buffer16.ptr,
                                                    (int32_t)windows_context->buffer16.len);
            if (0 > n16) PREUVE__ASSERT(0); // && "Windows API failed to convert utf8 to utf16"

            // write to the console
            WriteConsoleW(windows_context->handle_stdout, windows_context->buffer16.ptr, n16, 0, 0);
        }
        if (leftovers.len)
        {
            // Restore the leftovers at the begining of the stream buffer, so the
            // incomplete sequence can become completed.
            memmove(stream->buffer.ptr, leftovers.ptr, (size_t)leftovers.len);
        }
        stream->end = leftovers.len;
    }
    else
    {
        // In file or pipe mode, we can write directly.
        int32_t dummy = 0;
        WriteFile(windows_context->handle_stdout, stream->buffer.ptr, (int32_t)stream->end, &dummy, 0);
        stream->end = 0;
    }
}

Preuve_OutStream_t preuve_os_stdout_init(Preuve_Str_t buffer)
{
    enum
    {
        // In therms of memory, the worse case scenario is that the string in the
        // buffer is entirely ascii and therefore we need 1 x u16 for each bytes.
        PREUVE_WINDOWS_UTF16_CONVERSION_BUFFER_LEN = PREUVE__STDOUT_BUFFER_LEN + 1,
    };

    // Build the OS context
    static uint16_t                  s_buffer16[PREUVE_WINDOWS_UTF16_CONVERSION_BUFFER_LEN] = {0};
    static Preuve_OsContextWindows_t s_windows;

    ptrdiff_t handle = GetStdHandle(STD_OUTPUT_HANDLE);
    s_windows = (Preuve_OsContextWindows_t){
        .buffer16 = {.ptr = s_buffer16, .len = PREUVE__COUNT_OF(s_buffer16)},
        .handle_stdout = handle,
    };

    int32_t            not_needed = 0;
    Preuve_OutStream_t std_out = {
        .buffer = buffer,
        .end = 0,
        .os_context = &s_windows,
        .flush = preuve_os_stdout_flush,
        .is_console = GetConsoleMode(handle, &not_needed),
    };
    return std_out;
}

#elif defined(PREUVE__ON_MAC)

#include <assert.h>
#include <stdbool.h>
#include <sys/sysctl.h>
#include <sys/types.h>
#include <unistd.h>

// NOTE: Mostly taken from this app note:
// [Technical Q&A QA1361: Detecting the Debugger](https://developer.apple.com/library/archive/qa/qa1361/_index.html)
bool preuve_os_is_debugger_active(void)
{
    int               junk;
    int               mib[4];
    struct kinfo_proc info;
    size_t            size;

    // Initialize the flags so that, if sysctl fails for some bizarre
    // reason, we get a predictable result.
    info.kp_proc.p_flag = 0;

    // Initialize mib, which tells sysctl the info we want, in this case
    // we're looking for information about a specific process ID.
    mib[0] = CTL_KERN;
    mib[1] = KERN_PROC;
    mib[2] = KERN_PROC_PID;
    mib[3] = getpid();

    // Call sysctl.

    size = sizeof(info);
    junk = sysctl(mib, sizeof(mib) / sizeof(*mib), &info, &size, NULL, 0);
    assert(junk == 0);

    // We're being debugged if the P_TRACED flag is set.
    return ((info.kp_proc.p_flag & P_TRACED) != 0);
}

void preuve_os_stdout_flush(Preuve_OutStream_t *stream)
{
    PREUVE__ASSERT(stream);
    Preuve_Str_t to_flush = {.ptr = stream->buffer.ptr, .len = stream->end};

    // On those platform where utf8 is the default, we simply use the c standard
    // library.
    fwrite(to_flush.ptr, sizeof(*to_flush.ptr), (size_t)to_flush.len, stdout);
    stream->end = 0;
}

Preuve_OutStream_t preuve_os_stdout_init(Preuve_Str_t buffer)
{
    Preuve_OutStream_t std_out = {
        .buffer = buffer,
        .end = 0,
        .os_context = NULL,
        .flush = preuve_os_stdout_flush,
        .is_console = isatty((int)STDOUT_FILENO),
    };
    return std_out;
}

#elif defined(PREUVE__ON_LINUX)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

bool preuve_os_is_debugger_active(void)
{
    // NOTE: tracerpid is the process id of the application that is tracing this process (typically 0, when it is not
    // being traced). We assume that if we have an ID, we are being debugged.
    FILE *f = fopen("/proc/self/status", "r");
    PREUVE__ASSERT(f);

    char line[256] = {0};
    while (fgets(line, sizeof(line), f))
    {
        if (strncmp(line, "TracerPid:", 10) == 0)
        {
            fclose(f);
            return atoi(line + strlen("TracerPid:")) != 0;
        }
    }
    fclose(f);
    return false;
}

void preuve_os_stdout_flush(Preuve_OutStream_t *stream)
{
    PREUVE__ASSERT(stream);
    Preuve_Str_t to_flush = {.ptr = stream->buffer.ptr, .len = stream->end};

    // On those platform where utf8 is the default, we simply use the c standard
    // library.
    fwrite(to_flush.ptr, sizeof(*to_flush.ptr), (size_t)to_flush.len, stdout);
    stream->end = 0;
}

Preuve_OutStream_t preuve_os_stdout_init(Preuve_Str_t buffer)
{
    Preuve_OutStream_t std_out = {
        .buffer = buffer,
        .end = 0,
        .os_context = NULL,
        .flush = preuve_os_stdout_flush,
        .is_console = isatty((int)STDOUT_FILENO),
    };
    return std_out;
}
#endif // END: OS

Preuve_Summary_t preuve_main(int argc, char *argv[])
{
    Preuve_StrBuffer_t args = {0};
    {
        enum
        {
            MAX_ARGS_COUNT = 10
        };
        static Preuve_Str_t s_mem[MAX_ARGS_COUNT] = {0};

        Preuve_StrBuffer_t args_buffer = {.ptr = s_mem, .len = PREUVE__COUNT_OF(s_mem)};
        args = preuve_build_args(args_buffer, argc, argv);
    }

    (void)args; //< Not used currently.

    // Init stdout stream (our custom version of printf/putc)
    Preuve_OutStream_t stream;
    {
        static uint8_t mem[PREUVE__STDOUT_BUFFER_LEN] = {0};
        Preuve_Str_t   buffer = {.ptr = mem, .len = PREUVE__COUNT_OF(mem)};
        stream = preuve_os_stdout_init(buffer);
    }

    // `PREUVE_GLOBAL_test_ctx` is a global variable that is shared between the test executor
    // and the test cases.
    PREUVE_GLOBAL_test_ctx = (Preuve_TestContext_t){
        .stream = &stream,
        .is_debugger_active = preuve_os_is_debugger_active(),
        .current_test_case = NULL,
    };

    // `PREUVE_GLOBAL_tests_cases_list` is a global variable that stores a linked list.
    // Using a linker trick, all the declared tests will be appended to this list.
    // All of this will happen before the `main()` is executed.
    Preuve_TestCaseList_t const the_tests_to_run = PREUVE_GLOBAL_tests_cases_list;

    // Execute the tests!
    Preuve_Summary_t const tests_summary = preuve_run_all_tests(&stream, the_tests_to_run);

    // Don't forget to flush!
    stream.flush(&stream);
    return tests_summary;
}

// Define this Preprocessor if you want to manage the main yourself.
#if !defined(PREUVE_NO_MAIN)

int main(int argc, char *argv[])
{
    Preuve_Summary_t const tests_summary = preuve_main(argc, argv);
    return tests_summary.tests_failed > 0;
}

#endif // !defined(PREUVE_NO_MAIN)

// Preuve global variables
Preuve_TestContext_t  PREUVE_GLOBAL_test_ctx;         //< Store data between preuve_main and the tests.
Preuve_TestCaseList_t PREUVE_GLOBAL_tests_cases_list; //< Linked list of tests cases

#endif // PREUVE_IMPLEMENTATION
