#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./json.h"
#include <standardloop/collections.h>
#include <standardloop/dynstring.h>
#include <standardloop/util.h>
#include <sys/_types/_u_int64_t.h>

static void advanceChar(JSONLexer *);
static void skipWhitespace(JSONLexer *);

// static char *makeStringLiteral(JSONLexer *);
// static char *makeNumberLiteral(JSONLexer *);
// static char *makeNULLLiteral(JSONLexer *);
// static char *makeBoolLiteral(JSONLexer *);
//
// static bool isDigitOrMinusSign(char);

static void reload(JSONLexer *lexer);
static char peek(JSONLexer *lexer, size_t offset);

static char peek(JSONLexer *lexer, size_t offset)
{
    size_t target_pos = lexer->cursor + offset;

    // If target position extends past loaded bytes, attempt to top-off the
    // buffer
    while (target_pos >= lexer->bytes_in_buffer && !lexer->eof_reached)
    {
        size_t space_left = SL_JSON_BUFFER_SIZE - lexer->bytes_in_buffer;

        // Cannot fit more lookahead in the buffer window
        if (space_left == 0)
        {
            break;
        }
        // Read into the unused trailing space of the buffer
        size_t read_bytes = fread(lexer->buffer + lexer->bytes_in_buffer, 1,
                                  space_left, lexer->file_ptr);

        lexer->bytes_in_buffer += read_bytes;

        if (read_bytes == 0)
        {
            lexer->eof_reached = true;
        }
    }
    // Return character if target is within loaded bounds, else EOF
    if (target_pos < lexer->bytes_in_buffer)
    {
        return lexer->buffer[target_pos];
    }

    return NULL_CHAR;
}

static void reload(JSONLexer *lexer)
{
    if (lexer->cursor >= SL_JSON_CHUNK_SIZE)
    {
        // printf("reloading!");
        size_t shift = SL_JSON_CHUNK_SIZE;
        size_t keep = (lexer->bytes_in_buffer > shift)
                          ? (lexer->bytes_in_buffer - shift)
                          : 0;

        if (keep > 0)
        {
            memmove(lexer->buffer, lexer->buffer + shift, keep);
        }

        lexer->cursor -= shift;
        lexer->bytes_in_buffer = keep;

        if (!lexer->eof_reached)
        {
            size_t read_bytes = fread(lexer->buffer + lexer->bytes_in_buffer, 1,
                                      SL_JSON_CHUNK_SIZE, lexer->file_ptr);
            lexer->bytes_in_buffer += read_bytes;
            if (read_bytes < SL_JSON_CHUNK_SIZE)
            {
                lexer->eof_reached = true;
            }
        }
    }
}

extern bool IsJSONTokenValueType(JSONToken *token, bool check_starters)
{
    if (token->type == JSONTokenString || token->type == JSONTokenNumber ||
        token->type == JSONTokenBoolTrue || token->type == JSONTokenBoolFalse ||
        token->type == JSONTokenNULL)
    {
        return true;
    }
    else if ((token->type == JSONTokenOpenCurlyBrace ||
              token->type == JSONTokenOpenBracket) &&
             check_starters)
    {
        return true;
    }
    return false;
}

extern JSONLexer *JSONLexerInit(FILE *file_ptr)
{
    assert(file_ptr != NULL);
    JSONLexer *lexer = malloc(sizeof(JSONLexer));
    lexer->file_ptr = file_ptr;
    lexer->cursor = 0;
    lexer->bytes_in_buffer = 0;
    lexer->eof_reached = false;
    lexer->state = JSONLexerStateStartStream;
    // quoted_scalar

    // Read initial 4096 bytes into Left Half
    size_t read_bytes =
        fread(lexer->buffer, 1, SL_JSON_CHUNK_SIZE, lexer->file_ptr);
    lexer->bytes_in_buffer = read_bytes;
    if (read_bytes < SL_JSON_CHUNK_SIZE)
    {
        lexer->eof_reached = true;
    }

    // Assign first character directly
    if (lexer->bytes_in_buffer > 0)
    {
        lexer->current_char = lexer->buffer[0];
    }
    else
    {
        lexer->current_char = NULL_CHAR;
    }
    lexer->obj_list_stack = StackInitDefault();
    // StackPrint(lexer->flow_stack);
    return lexer;
}

static void advanceChar(JSONLexer *lexer)
{
    if (lexer->current_char != NULL_CHAR)
    {
        lexer->cursor++;
        reload(lexer);
        lexer->current_char = peek(lexer, 0);
    }
}

static void skipWhitespace(JSONLexer *lexer)
{
    while (lexer->current_char == SPACE_CHAR ||
           lexer->current_char == TAB_CHAR ||
           lexer->current_char == NEWLINE_CHAR ||
           lexer->current_char == CARRIAGE_CHAR)
    {
        if (lexer->current_char == NEWLINE_CHAR)
        {
            lexer->line++;
        }
        advanceChar(lexer);
    }
}

extern JSONToken *JSONTokenInit(enum JSONTokenType type, u_int32_t start,
                                u_int32_t end, u_int32_t line_num,
                                char *literal)
{
    JSONToken *token = malloc(sizeof(JSONToken));
    if (token == NULL)
    {
        errno = ENOMEM;
        return NULL;
    }
    token->type = type;
    token->start = start;
    token->end = end;
    token->literal = literal;
    token->line = line_num;
    return token;
}

[[maybe_unused]] static bool isDigitOrMinusSign(char test)
{
    if (isdigit(test) || test == DASH_MINUS_CHAR)
    {
        return true;
    }
    return false;
}

static JSONToken *handleJSONLexerStateStartStream(JSONLexer *lexer)
{
    assert(lexer->state == JSONLexerStateStartStream);

    lexer->state = JSONLexerStateNormal;
    return JSONTokenInit(JSONTokenStartStream, 0, 0, lexer->line, NULL);
}

static JSONToken *handleJSONLexerStateFoundEOF(JSONLexer *lexer)
{
    assert(lexer->state == JSONLexerStateFoundEOF);

    return JSONTokenInit(JSONTokenEndStream, 0, 0, lexer->line, NULL);
}

static void pushObjListToStack(Stack *s, char c)
{
    char *flow_entry_char = malloc(sizeof(char));
    *flow_entry_char = c;
    Item *flow_entry = ItemInit(flow_entry_char, &SL_COLLECTIONS_TYPE_STRING,
                                &ITEM_VALUE_STRING_DEFAULT_OPERATIONS);
    StackPush(s, flow_entry);
}

static char *eatStringLiteral(JSONLexer *lexer)
{
    assert(lexer != NULL);

    DynString *str = DynStringDefaultInit();

    assert(lexer->current_char == DOUBLE_QUOTES_CHAR);
    advanceChar(lexer);
    size_t chars_found = 0;
    while (ALWAYS)
    {
        if (lexer->current_char == NULL_CHAR)
        {
            break;
        }
        else if (lexer->current_char == '\\')
        {
            advanceChar(lexer);
        }
        else if (lexer->current_char == DOUBLE_QUOTES_CHAR)
        {
            advanceChar(lexer);
            break;
        }

        DynStringAddCharAt(str, chars_found, lexer->current_char);
        chars_found++;
        advanceChar(lexer);
    }

    DynStringTrimEnd(str);
    char *ret_val = str->value;
    free(str); // only free the pointer to the DynString, not the
               // DynString->value
    return ret_val;
}

static char *eatNumberLiteral(JSONLexer *lexer)
{
    assert(lexer != NULL);

    u_int8_t minus_count = 0;
    DynString *str = DynStringDefaultInit();
    u_int64_t chars_found = 0;
    if (lexer->current_char == DASH_MINUS_CHAR)
    {
        DynStringAddCharAt(str, chars_found, lexer->current_char);
        chars_found++;
        minus_count++;
        advanceChar(lexer);
        if (!isdigit(lexer->current_char))
        {
            DynStringFree(str);
            return NULL;
        }
    }

    u_int8_t decimal_count = 0;
    u_int8_t science_count = 0;
    u_int8_t plus_count = 0;

    while (ALWAYS)
    {
        if (lexer->current_char == DOT_CHAR)
        {
            decimal_count++;
            if (decimal_count > 1 || (decimal_count == 1 && science_count >= 1))
            {
                DynStringFree(str);
                return NULL;
            }
        }
        else if (lexer->current_char == 'e' || lexer->current_char == 'E')
        {
            science_count++;
            if (science_count > 1)
            {
                DynStringFree(str);
                return NULL;
            }
        }
        else if (lexer->current_char == DASH_MINUS_CHAR)
        {
            minus_count++;
            if (minus_count > 2)
            {
                DynStringFree(str);
                return NULL;
            }
        }
        else if (lexer->current_char == PLUS_CHAR)
        {
            plus_count++;
            if (plus_count > 1)
            {
                DynStringFree(str);
                return NULL;
            }
        }
        else if (lexer->current_char == NULL_CHAR ||
                 !isdigit(lexer->current_char))
        {
            break;
        }
        DynStringAddCharAt(str, chars_found, lexer->current_char);
        chars_found++;
        advanceChar(lexer);
    }

    DynStringTrimEnd(str); // don't think we need this
    char *ret_val = str->value;
    free(str); // only free the pointer to the DynString, not the
               // DynString->value
    return ret_val;
}

static bool isNULLLiteral(JSONLexer *lexer)
{
    return (lexer->current_char == 'n' && peek(lexer, 0) == 'n' &&
            peek(lexer, 1) == 'u' && peek(lexer, 2) == 'l' &&
            peek(lexer, 3) == 'l');
}

static bool isBoolTrueLiteral(JSONLexer *lexer)
{
    return (lexer->current_char == 't' && peek(lexer, 0) == 't' &&
            peek(lexer, 1) == 'r' && peek(lexer, 2) == 'u' &&
            peek(lexer, 3) == 'e');
}

static bool isBoolFalseLiteral(JSONLexer *lexer)
{
    return (lexer->current_char == 'f' && peek(lexer, 0) == 'f' &&
            peek(lexer, 1) == 'a' && peek(lexer, 2) == 'l' &&
            peek(lexer, 3) == 's' && peek(lexer, 4) == 'e');
}

static JSONToken *handleJSONLexerStateNormal(JSONLexer *lexer)
{
    assert(lexer->state == JSONLexerStateNormal);
    u_int32_t curr_pos = lexer->cursor;
    if (lexer->current_char == NULL_CHAR)
    {
        lexer->state = JSONLexerStateFoundEOF;
        return handleJSONLexerStateFoundEOF(lexer);
    }
    else if (lexer->current_char == CURLY_OPEN_CHAR)
    {
        pushObjListToStack(lexer->obj_list_stack, CURLY_OPEN_CHAR);
        advanceChar(lexer);
        return JSONTokenInit(JSONTokenOpenCurlyBrace, curr_pos,
                             lexer->cursor + 1, lexer->line,
                             JSON_TOKEN_OPEN_CURLY_BRACE_STRING);
    }
    else if (lexer->current_char == CURLY_CLOSE_CHAR)
    {
        if (StackSize(lexer->obj_list_stack) == 0)
        {
            advanceChar(lexer);
            return JSONTokenInit(JSONTokenIllegal, curr_pos, lexer->cursor + 1,
                                 lexer->line, NULL);
        }
        else
        {
            if (*(char *)StackPeek(lexer->obj_list_stack)->value !=
                CURLY_OPEN_CHAR)
            {
                advanceChar(lexer);
                return JSONTokenInit(JSONTokenIllegal, curr_pos,
                                     lexer->cursor + 1, lexer->line, NULL);
            }
            else
            {
                ItemFree(StackPop(lexer->obj_list_stack));
            }
        }
        advanceChar(lexer);
        return JSONTokenInit(JSONTokenCloseCurlyBrace, curr_pos,
                             lexer->cursor + 1, lexer->line,
                             JSON_TOKEN_CLOSE_CURLY_BRACE_STRING);
    }
    else if (lexer->current_char == BRACKET_OPEN_CHAR)
    {
        pushObjListToStack(lexer->obj_list_stack, BRACKET_OPEN_CHAR);
        advanceChar(lexer);
        return JSONTokenInit(JSONTokenOpenBracket, curr_pos, lexer->cursor + 1,
                             lexer->line, JSON_TOKEN_OPEN_BRACKET_STRING);
    }
    else if (lexer->current_char == BRACKET_CLOSE_CHAR)
    {
        if (StackSize(lexer->obj_list_stack) == 0)
        {
            advanceChar(lexer);
            return JSONTokenInit(JSONTokenIllegal, curr_pos, lexer->cursor + 1,
                                 lexer->line, NULL);
        }
        else
        {
            if (*(char *)StackPeek(lexer->obj_list_stack)->value !=
                BRACKET_OPEN_CHAR)
            {
                advanceChar(lexer);
                return JSONTokenInit(JSONTokenIllegal, curr_pos,
                                     lexer->cursor + 1, lexer->line, NULL);
            }
            else
            {
                // Log(ERROR, "%d", StackSize(lexer->flow_stack));
                ItemFree(StackPop(lexer->obj_list_stack));
                // Log(ERROR, "%d", StackSize(lexer->flow_stack));
            }
        }
        advanceChar(lexer);
        return JSONTokenInit(JSONTokenCloseBracket, curr_pos, lexer->cursor + 1,
                             lexer->line, JSON_TOKEN_CLOSE_BRACKET_STRING);
    }
    else if (lexer->current_char == COMMA_CHAR)
    {
        advanceChar(lexer);
        return JSONTokenInit(JSONTokenComma, curr_pos, lexer->cursor + 1,
                             lexer->line, JSON_TOKEN_COMMA_STRING);
    }
    else if (lexer->current_char == COLON_CHAR)
    {
        advanceChar(lexer);
        return JSONTokenInit(JSONTokenColon, curr_pos, lexer->cursor + 1,
                             lexer->line, JSON_TOKEN_COLON_STRING);
    }
    else if (lexer->current_char == DOUBLE_QUOTES_CHAR)
    {
        char *string_literal = eatStringLiteral(lexer);
        if (string_literal == NULL)
        {
            return JSONTokenInit(JSONTokenIllegal, curr_pos, lexer->cursor + 1,
                                 lexer->line, NULL);
        }
        else
        {
            return JSONTokenInit(JSONTokenString, curr_pos, lexer->cursor + 1,
                                 lexer->line, string_literal);
        }
    }
    else if (isNULLLiteral(lexer))
    {
        assert(lexer->current_char == 'n');
        advanceChar(lexer); // u
        advanceChar(lexer); // l
        advanceChar(lexer); // l
        advanceChar(lexer); // move past
        return JSONTokenInit(JSONTokenNULL, curr_pos, lexer->cursor + 1,
                             lexer->line, NULL);
    }
    else if (isBoolTrueLiteral(lexer))
    {
        assert(lexer->current_char == 't');
        advanceChar(lexer); // r
        advanceChar(lexer); // u
        advanceChar(lexer); // e
        advanceChar(lexer); // move past
        return JSONTokenInit(JSONTokenBoolTrue, curr_pos, lexer->cursor + 1,
                             lexer->line, NULL);
    }
    else if (isBoolFalseLiteral(lexer))
    {
        assert(lexer->current_char == 'f');
        advanceChar(lexer); // a
        advanceChar(lexer); // l
        advanceChar(lexer); // s
        advanceChar(lexer); // e
        advanceChar(lexer); // move past
        return JSONTokenInit(JSONTokenBoolFalse, curr_pos, lexer->cursor + 1,
                             lexer->line, NULL);
    }
    else if (isDigitOrMinusSign(lexer->current_char))
    {
        char *number_literal = eatNumberLiteral(lexer);
        if (number_literal == NULL)
        {
            return JSONTokenInit(JSONTokenIllegal, curr_pos, lexer->cursor + 1,
                                 lexer->line, NULL);
        }
        else
        {
            return JSONTokenInit(JSONTokenNumber, curr_pos, lexer->cursor + 1,
                                 lexer->line, number_literal);
        }
    }

    advanceChar(lexer);
    return JSONTokenInit(JSONTokenIllegal, curr_pos, lexer->cursor + 1,
                         lexer->line, NULL);
}

extern JSONToken *JSONLex(JSONLexer *lexer)
{
    skipWhitespace(lexer);
    if (lexer->state == JSONLexerStateStartStream)
    {
        return handleJSONLexerStateStartStream(lexer);
    }

    if (lexer->current_char == NULL_CHAR)
    {
        // Log(DEBUG, "%d", __LINE__);
        lexer->state = JSONLexerStateFoundEOF;
        return handleJSONLexerStateFoundEOF(lexer);
    }

    if (lexer->state == JSONLexerStateNormal)
    {
        return handleJSONLexerStateNormal(lexer);
    }

    return NULL;
}

static bool doesTokenTypeHaveLiteral(enum JSONTokenType type)
{
    return type == JSONTokenString || type == JSONTokenNumber;
}

extern void JSONTokenPrint(JSONToken *token, bool print_literal)
{
    if (token == NULL)
    {
        errno = EINVAL;
        return;
    }
    printf("Line: %u Place: %u - %u ", token->line, token->start, token->end);
    switch (token->type)
    {
    case JSONTokenStartStream:
        printf("Kind: JSONTokenStartStream");
        break;
    case JSONTokenEndStream:
        printf("Kind: JSONTokenEndStream");
        break;
    case JSONTokenColon:
        printf("Kind: JSONTokenColon");
        break;
    case JSONTokenOpenCurlyBrace:
        printf("Kind: JSONTokenOpenCurlyBrace");
        break;
    case JSONTokenCloseCurlyBrace:
        printf("Kind: JSONTokenCloseCurlyBrace");
        break;
    case JSONTokenOpenBracket:
        printf("Kind: JSONTokenOpenBracket");
        break;
    case JSONTokenCloseBracket:
        printf("Kind: JSONTokenCloseBracket");
        break;
    case JSONTokenComma:
        printf("Kind: JSONTokenComma");
        break;
    case JSONTokenString:
        printf("Kind: JSONTokenString");
        break;
    case JSONTokenNumber:
        printf("Kind: JSONTokenNumber");
        break;
    case JSONTokenBoolTrue:
        printf("Kind: JSONTokenBoolTrue");
        break;
    case JSONTokenBoolFalse:
        printf("Kind: JSONTokenBoolFalse");
        break;
    case JSONTokenNULL:
        printf("Kind: JSONTokenNULL");
        break;
    case JSONTokenIllegal:
    default:
        printf("Kind: JSONTokenIllegal");
        break;
    }
    if (print_literal && doesTokenTypeHaveLiteral(token->type))
    {
        if (token->type == JSONTokenString)
        {
            printf(": \"%s\"\n", token->literal);
        }
        else
        {
            printf(": %s\n", token->literal);
        }
    }
    else
    {
        printf("\n");
    }
}

extern void JSONTokenFree(JSONToken *token)
{
    if (token == NULL)
    {
        errno = EINVAL;
        return;
    }

    if (token->type == JSONTokenString || token->type == JSONTokenNumber)
    {
        if (token->literal != NULL)
        {
            free(token->literal);
        }
    }
    free(token);
}

extern void JSONLexerFree(JSONLexer *lexer)
{
    if (lexer == NULL)
    {
        errno = EINVAL;
        return;
    }
    if (lexer->obj_list_stack)
    {
        StackFree(lexer->obj_list_stack);
    }

    free(lexer);
}

extern void JSONLexerDebugTest(FILE *file_ptr)
{
    JSONLexer *lexer = JSONLexerInit(file_ptr);

    while (ALWAYS)
    {
        JSONToken *token = JSONLex(lexer);
        JSONTokenPrint(token, true);
        if (token->type == JSONTokenEndStream)
        {
            JSONTokenFree(token);
            break;
        }
        // else if (token->type == JSONTokenIllegal)
        // {
        //     JSONTokenFree(token);
        //     JSONLexerFree(lexer);
        //     printf("JSON is invalid!\n");
        //     return NULL;
        // }
        JSONTokenFree(token);
    }
    JSONLexerFree(lexer);
}
