#include <_string.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./json.h"

static void testJSONLexerInit()
{
    // char *input_str = strdup("{\"hi\": \"bye\"}");
    char *input_str = strdup("{\"hi\": nul}");
    size_t input_str_len = strlen(input_str);
    FILE *file_ptr = fmemopen((void *)input_str,
                              input_str_len == 0 ? 1 : input_str_len, "rb");
    JSONLexerDebugTest(file_ptr);
}

extern void TestLexer()
{
    testJSONLexerInit();
}
