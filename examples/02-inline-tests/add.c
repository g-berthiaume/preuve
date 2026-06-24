#include "add.h"
static int add_internal(int a, int b);

//
// The api implementation
//
int add(int a, int b)
{
    return add_internal(a, b); //
}

static int add_internal(int a, int b)
{
    return a + b; //
}


#ifdef RUN_UNIT_TESTS // Defined in the makefile (this is not necessary, but it's a good practice.)

//
// "Inline" Tests cases
// They allow you to easily test internal (static) functions.
//
#include "preuve.h"

TEST("add", "internal should add 2 numbers")
{
    int const a = 2;
    int const b = 3;
    VERIFY_EQUAL(5, add_internal(a, b));
}

TEST("add", "adding a number to its additive inverse returns zero")
{
    int const a = 2;
    int const b = 3;
    VERIFY_EQUAL(0, add(-a, a));
    VERIFY_EQUAL(0, add(-b, b));
}

#endif // #ifdef PREUVE_RUN
