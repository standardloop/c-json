/**
 * @file json.h
 * @headerfile json.h <standardloop/json.h>
 * @brief A C library for having a JSON variable in C.
 */

#ifndef STANDARDLOOP_JSON_H
#define STANDARDLOOP_JSON_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/collections.h>
#include <standardloop/util.h>

// ————————— JSON START —————————
/// @cond INTERNAL
#define JSON_BOOL_TRUE "true"
#define JSON_BOOL_FALSE "false"
#define JSON_NULL "null"
/// @endcond

// extern ItemValueOperations ItemValueJSONValueOperations;

typedef Item JSON; // a single Item

extern JSON *JSONInit();
extern void JSONFree(JSON *json);
extern void JSONPrint(JSON *json);

// ----
extern JSON *StringToJSON(char *input_str, size_t input_str_len);
extern JSON *JSONFromFile(char *file_name);
extern char *JSONToString(JSON *json);

/// @cond INTERNAL
extern void TestJSON();
/// @endcond
// ————————— JSON END —————————

// ————————— LEXER START —————————
#define NULL_CHAR_STRING "\0"
#define JSON_TOKEN_OPEN_CURLY_BRACE_STRING "{"
#define JSON_TOKEN_CLOSE_CURLY_BRACE_STRING "}"
#define JSON_TOKEN_OPEN_BRACKET_STRING "["
#define JSON_TOKEN_CLOSE_BRACKET_STRING "]"
#define JSON_TOKEN_COLON_STRING ":"
#define JSON_TOKEN_COMMA_STRING ","

enum JSONTokenType
{
    JSONTokenStartStream,
    JSONTokenEndStream,
    JSONTokenColon,
    JSONTokenOpenCurlyBrace,
    JSONTokenCloseCurlyBrace,
    JSONTokenOpenBracket,
    JSONTokenCloseBracket,
    JSONTokenComma,
    JSONTokenString,
    JSONTokenNumber,
    JSONTokenBoolTrue,
    JSONTokenBoolFalse,
    JSONTokenNULL,
    JSONTokenIllegal,
};

enum JSONLexerState
{
    JSONLexerStateStartStream,
    JSONLexerStateNormal,
    JSONLexerStateFoundEOF,
};

typedef struct
{
    enum JSONTokenType type;
    u_int32_t start;
    u_int32_t end;
    u_int32_t line;
    char *literal;
} JSONToken;

#define CHUNK_SIZE 4096
#define BUFFER_SIZE (CHUNK_SIZE * 2)

typedef struct
{
    FILE *file_ptr;
    char buffer[BUFFER_SIZE];
    size_t cursor;
    size_t bytes_in_buffer;
    u_int32_t line;
    char current_char;
    bool eof_reached;
    Stack *obj_list_stack;
    enum JSONLexerState state;
} JSONLexer;

/// @cond INTERNAL
extern void TestLexer();
extern void JSONLexerDebugTest(FILE *file_ptr);
/// @endcond

extern JSONLexer *JSONLexerInit(FILE *file_ptr);
extern void JSONLexerFree(JSONLexer *);
extern JSONToken *JSONLex(JSONLexer *);
extern void JSONTokenPrint(JSONToken *, bool);
extern void JSONTokenFree(JSONToken *);
extern bool IsJSONTokenValueType(JSONToken *, bool);

extern JSONToken *JSONTokenInit(enum JSONTokenType, u_int32_t, u_int32_t,
                                u_int32_t, char *);

// ————————— LEXER END —————————

// ————————— PARSER START —————————
typedef struct
{
    JSONLexer *lexer;
    JSONToken *current_token;
    JSONToken *peek_token;
    bool input_error;
    bool memory_error;
    char *error_message;
    int64_t list_nested;
    int64_t obj_nested;
} JSONParser;

extern JSONParser *JSONParserInit(FILE *file_ptr);
extern void PrintJSONParserError(JSONParser *);
extern void JSONParserFree(JSONParser *);
extern void PrintJSONParserErrorLine(JSONParser *);
extern JSON *JSONParse(JSONParser *);

// ————————— PARSER END —————————

#endif
