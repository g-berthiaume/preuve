#define PREUVE_IMPLEMENTATION
#include "preuve.h"
#include <errno.h>

TEST("strtol is 🔥", "it should parse negative numbers")
{
    errno = 0;
    long num = strtol("-123", NULL, 10);
    VERIFY_EQUAL(num, -123);
    VERIFY_EQUAL(errno, 0);
}

// v Skip this test for now
SKIP_TEST("strtol is 🔥", "it should parse explicit plus sign") 
{
    errno = 0;
    char *end;
    long num = strtol("+42", &end, 10);
    VERIFY_EQUAL(num, 42);
    VERIFY_EQUAL(errno, 0);
    VERIFY_EQUAL(*end, '\0');
}

