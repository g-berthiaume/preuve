#define PREUVE_IMPLEMENTATION
#include "preuve.h"

TEST("keep this test", "1")
{
    VERIFY(1 != 2);
    VERIFY_EQUAL(1, 1);
}

SKIP_TEST("skip this test", "2")
{
    VERIFY(1 == 2);     // Fail
    VERIFY_EQUAL(1, 2); // Fail
}

TEST("keep this test", "3")
{
    VERIFY(1);
    VERIFY_EQUAL(1, 1);
}
