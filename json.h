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

/**
 * @brief The JSONValueType enum that stores the types for JSON values.
 */
enum JSONValueType
{
    /** Object. ex `{}`. */
    JSONOBJ_t,
    /** Integer Number. ex `1`. */
    JSONNUMBER_INT_t,
    /** Double Number. ex `1.1`. */
    JSONNUMBER_DOUBLE_t,
    /** String. ex `"hello"`. */
    JSONSTRING_t,
    /** Boolean. ex `true`. */
    JSONBOOL_t,
    /** Null. ex `null`. */
    JSONNULL_t,
    /** List. ex `[]`. */
    JSONLIST_t,
};

typedef struct
{
    enum JSONValueType value_type;

    union
    {
        List *list;
        HashMap *obj;
        int64_t *num_int;
        double *num_double;
        // void *null_json; // if null, then do need to hold it
        char *str;
        bool *boolean;
    };
} JSONValue;

extern JSONValue *JSONValueBlankInit();
extern JSONValue *JSONValueInit(enum JSONValueType value_type, void *value);

extern char *JSONValueToString(void *value);
extern void JSONValueFree(void *value);
extern void JSONValuePrint(void *value);
extern void *JSONValueDuplicate(void *value);

extern ItemValueOperations ItemValueJSONValueOperations;

typedef struct
{
    Item *root;
} JSON;

extern JSON *JSONInit();
extern void JSONFree(JSON *json);
extern void JSONPrint(JSON *json);
extern JSONValue *JSONGetRoot(JSON *json);

// ----

extern JSON *JSONInit();
extern JSON *StringToJSON(char *input_str, size_t input_str_len);
extern JSON *JSONFromFile(char *file_name);
extern char *JSONToString(JSON *);

extern void TestJSON();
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
extern void FreeJSONParser(JSONParser *);
extern void PrintJSONParserErrorLine(JSONParser *);
extern void FreeJSONValue(JSONValue *, bool);
extern JSON *JSONParse(JSONParser *);

// ————————— PARSER END —————————

#endif
