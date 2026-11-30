#include <_string.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./json.h"

#define ASSERT_TOKEN(expected_type, msg)                                      \
    token = JSONLex(lexer);                                                   \
    TestCaseVerify(true, msg, token != NULL && token->type == expected_type); \
    JSONTokenFree(token);

#define ASSERT_TOKEN_WITH_VAL(expected_type, expected_val, msg)     \
    token = JSONLex(lexer);                                         \
    TestCaseVerify(true, msg,                                       \
                   token != NULL && token->type == expected_type && \
                       token->literal != NULL &&                    \
                       strcmp(token->literal, expected_val) == 0);  \
    JSONTokenFree(token);

[[maybe_unused]] static void testOnlyArray()
{
    FILE *file_ptr = fopen("./testfiles/only/array.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenOpenBracket, "[");
    ASSERT_TOKEN(JSONTokenCloseBracket, "]");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyBoolTrue()
{
    FILE *file_ptr = fopen("./testfiles/only/bool-true.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenBoolTrue, "true");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyBoolFalse()
{
    FILE *file_ptr = fopen("./testfiles/only/bool-false.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenBoolFalse, "false");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyNull()
{
    FILE *file_ptr = fopen("./testfiles/only/null.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenNULL, "null");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyNumberFloat()
{
    FILE *file_ptr = fopen("./testfiles/only/number-float.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "1.1", "number should be 1.1");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyNumberInt()
{
    FILE *file_ptr = fopen("./testfiles/only/number-int.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "1", "number should be 1");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyObject()
{
    FILE *file_ptr = fopen("./testfiles/only/object.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenOpenCurlyBrace, "{");
    ASSERT_TOKEN(JSONTokenCloseCurlyBrace, "}");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnlyString()
{
    FILE *file_ptr = fopen("./testfiles/only/string.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "hello",
                          "string should be \"hello\"");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testOnly()
{
    testOnlyArray();
    testOnlyBoolTrue();
    testOnlyBoolFalse();
    testOnlyNull();
    testOnlyNumberFloat();
    testOnlyNumberInt();
    testOnlyObject();
    testOnlyString();
}

[[maybe_unused]] static void testJSONLexerInit()
{
    // char *input_str = strdup("{\"hi\": \"bye\"}");
    char *input_str = strdup("[1,1,1,1,1,1,1]");
    size_t input_str_len = strlen(input_str);
    FILE *file_ptr = fmemopen((void *)input_str,
                              input_str_len == 0 ? 1 : input_str_len, "rb");
    JSONLexerDebugTest(file_ptr);
}

[[maybe_unused]] static void testAllArrayStart()
{
    FILE *file_ptr = fopen("./testfiles/all/array-start.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenOpenBracket, "[");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "1", "number should be 1");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "-2", "number should be -2");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "2.3", "number should be 2.3");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenNULL, "null");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenBoolTrue, "true");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenBoolFalse, "false");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenOpenCurlyBrace, "{");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "again",
                          "key should be called again");
    ASSERT_TOKEN(JSONTokenColon, ":");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "here",
                          "value should be called here");
    ASSERT_TOKEN(JSONTokenCloseCurlyBrace, "}");
    ASSERT_TOKEN(JSONTokenCloseBracket, "]");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testAllObjectStart()
{
    FILE *file_ptr = fopen("./testfiles/all/obj-start.json", "rb");
    TestCaseVerify(true, "File opened successfully", file_ptr != NULL);
    if (!file_ptr)
    {
        return;
    }

    JSONLexer *lexer = JSONLexerInit(file_ptr);
    JSONToken *token = NULL;

    ASSERT_TOKEN(JSONTokenStartStream, "Start");
    ASSERT_TOKEN(JSONTokenOpenCurlyBrace, "{");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "key", "key should be called key");
    ASSERT_TOKEN(JSONTokenColon, ":");
    ASSERT_TOKEN(JSONTokenOpenCurlyBrace, "{");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "nested",
                          "key should be called nested");
    ASSERT_TOKEN(JSONTokenColon, ":");
    ASSERT_TOKEN(JSONTokenOpenBracket, "[");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "1", "number should be 1");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "-2", "number should be -2");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN_WITH_VAL(JSONTokenNumber, "2.3", "number should be 2.3");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenNULL, "null");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenBoolTrue, "true");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenBoolFalse, "false");
    ASSERT_TOKEN(JSONTokenComma, ",");
    ASSERT_TOKEN(JSONTokenOpenCurlyBrace, "{");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "again",
                          "key should be called again");
    ASSERT_TOKEN(JSONTokenColon, ":");
    ASSERT_TOKEN_WITH_VAL(JSONTokenString, "here",
                          "value should be called here");
    ASSERT_TOKEN(JSONTokenCloseCurlyBrace, "}");
    ASSERT_TOKEN(JSONTokenCloseBracket, "]");
    ASSERT_TOKEN(JSONTokenCloseCurlyBrace, "}");
    ASSERT_TOKEN(JSONTokenCloseCurlyBrace, "}");
    ASSERT_TOKEN(JSONTokenEndStream, "Ensure end of stream is found");

    JSONLexerFree(lexer);
    fclose(file_ptr);
}

[[maybe_unused]] static void testAll()
{
    testAllArrayStart();
    testAllObjectStart();
}

extern void TestLexer()
{
    testOnly();
    testAll();
}
