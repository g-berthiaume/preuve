#define PREUVE_NO_MAIN //< When defined, you need to create the main yourself.
#define PREUVE_IMPLEMENTATION
#include "preuve.h"
#include <stdlib.h>

#define COUNT_OF(ARR) (sizeof(ARR) / sizeof(ARR[0]))

TEST("let's test string", "small strings")
{
    VERIFY_EQUAL_CSTR("equal", "equal");
    VERIFY_EQUAL_CSTR("not equal", "not aqual");

    VERIFY_NOT_EQUAL_CSTR("equal", "equal");
    VERIFY_NOT_EQUAL_CSTR("not equal", "not aqual");
}

TEST("let's test string", "big strings")
{
    #define MOZART                                                                                                     \
    "Born in Salzburg, Mozart quickly emerged as a child prodigy under the training of his father Leopold, a skilled " \
    "pedagogue. At the age of five he was already competent on keyboard and violin, had begun to compose, and had "    \
    "performed before European royalty. His father took him on a grand tour of Europe and then three trips to Italy. " \
    "At 17 he was a musician at the Salzburg court but grew restless and traveled in search of a better position. A "  \
    "fruitless journey in search of employment (1777-1779) led him to Paris, Mannheim, Munich, and eventually back "   \
    "to Salzburg. During this time he wrote his five violin concertos, the Sinfonia Concertante, various masses, and " \
    "the opera Idomeneo."

    char *mozart = MOZART;

    VERIFY_EQUAL_CSTR(mozart, mozart);     // equal
    VERIFY_EQUAL_CSTR(mozart, "!" MOZART); // error at the start
    VERIFY_EQUAL_CSTR(mozart, MOZART "!"); // error at the end

    // clang-format off
 #define MOZART_WITH_ERROR                                                                                             \
    "Born in Salzburg, Mozart quickly emerged as a child prodigy under the training of his father Leopold, a skilled " \
    "pedagogue. At the age of five he was already competent on keyboard and violin, had begun to compose, and had "    \
    "performed before European royalty. His father took him on a grand tour of Europe and then three trips to Italy. " \
    /*                                                  v                                                          */  \
    "At 17 he was a musician at the Salzburg court but gRew restless and traveled in search of a better position. A "  \
    "fruitless journey in search of employment (1777-1779) led him to Paris, Mannheim, Munich, and eventually back "   \
    "to Salzburg. During this time he wrote his five violin concertos, the Sinfonia Concertante, various masses, and " \
    "the opera Idomeneo."
    // clang-format on

    char *mozart_err = MOZART_WITH_ERROR;
    VERIFY_EQUAL_CSTR(mozart, mozart_err); // error in the middle
}

TEST("let's test array", "small arrays")
{

    int a[] = {1, 2, 3};
    int b[] = {1, 42, 3};

    VERIFY_EQUAL_ARRAY(COUNT_OF(a), a, COUNT_OF(a), a); // equal
    VERIFY_EQUAL_ARRAY(COUNT_OF(a), a, COUNT_OF(b), b); // not equal

    VERIFY_NOT_EQUAL_ARRAY(COUNT_OF(a), a, COUNT_OF(a), a); // equal
    VERIFY_NOT_EQUAL_ARRAY(COUNT_OF(a), a, COUNT_OF(b), b); // not equal
}

TEST("let's test array", "big arrays")
{
    size_t const a_len = 200;
    int         *a = malloc(sizeof(int) * a_len);
    int         *a_plus_1 = malloc(sizeof(int) * (a_len + 1));

    // invalid len
    VERIFY_EQUAL_ARRAY(a_len, a, a_len + 1, a_plus_1);

    // invalid pointer
    int *a_null = NULL;
    VERIFY_EQUAL_ARRAY(a_len, a, a_len, a_null);
    VERIFY_EQUAL_ARRAY(a_len, a_null, a_len, a);
    VERIFY_EQUAL_ARRAY(a_len, (int *)NULL, a_len, a); //< We need to cast if you want to use NULL directly.
}

int main(int argc, char *argv[])
{
    preuve_main(argc, argv);
    return 0;
}
