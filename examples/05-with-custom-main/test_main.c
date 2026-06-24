#define PREUVE_NO_MAIN //< When defined, you need to create the main yourself.
#define PREUVE_IMPLEMENTATION
#include "preuve.h"

TEST("my test group", "test name")
{
    VERIFY(1 != 2);
    VERIFY_EQUAL(1, 1);
}

int main(int argc, char *argv[])
{
    printf("Printing before executing preuve!\n");

    Preuve_Summary_t const tests_summary = preuve_main(argc, argv);

    printf("Printing after executing preuve!\n");
    printf("Total test: %d", tests_summary.tests_run);
    return 0;
}
