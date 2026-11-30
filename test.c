#include <stdlib.h>

#include "./json.h"
#include <standardloop/testing.h>

int main(void)
{
    TestingInit();
    // TestLexer();
    TestJSON();
    TestingTearDown();
    return EXIT_SUCCESS;
}
