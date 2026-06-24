#define PREUVE_API_WITH_PREFIX //< Add `PREUVE_` prefix to the API
#define PREUVE_IMPLEMENTATION
#include "preuve.h"

PREUVE_TEST("my test group", "test name")
{
    PREUVE_VERIFY(1 != 2);
    PREUVE_VERIFY_EQUAL(1, 1);
}
