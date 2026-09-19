#include <_string.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./json.h"

static void testJSONLexerInit()
{
    char *input = strdup("{}");
    JSONLexer *lexer = JSONLexerInit(input);
    TestCaseVerify(true, "", lexer != NULL);
    FreeJSONLexer(lexer);
}

extern void TestLexer()
{
    testJSONLexerInit();
}
