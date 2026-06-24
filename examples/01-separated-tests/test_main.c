// System Under Test (SUT)
#include "add.h"

// Unit test framework
#define PREUVE_IMPLEMENTATION
#include "preuve.h"

// Tests cases
TEST("add", "should add 2 numbers")
{
    int const a = 2;
    int const b = 3;
    VERIFY_EQUAL(5, add(a, b));
}

TEST("add", "adding a number to its additive inverse returns zero")
{
    int const a = 2;
    int const b = 3;
    VERIFY_EQUAL(0, add(-a, a));
    VERIFY_EQUAL(0, add(-b, b));
}
