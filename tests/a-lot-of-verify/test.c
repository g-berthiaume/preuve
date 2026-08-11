// What if you have a lot of VERIFY in the same test? does it still work?
// This is a stress tests to see how preuve behave.

#define PREUVE_IMPLEMENTATION
#include "preuve.h"
#include <stdint.h>

TEST("A lot of verify", "they succeed")
{
    for (uint64_t i = 0; i < (uint64_t)UINT32_MAX + 1; i++)
    {
        VERIFY_EQUAL(1, 1);
    }
}
