#include "./json.h"
#include <standardloop/testing.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    TestingInit();
    TestLexer();
    TestJSON();
    TestingTearDown();
    sleep(1);

    return EXIT_SUCCESS;
}
