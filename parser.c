#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/collections.h>
#include <standardloop/logger.h>

#include "./json.h"

#define ENTER_FUNC_LOG Log(TRACE, "entering %s...", __PRETTY_FUNCTION__);

static void nextJSONToken(JSONParser *);
static JSON *parse(JSONParser *);
static Item *parseList(JSONParser *);
static bool parseListErrorHelper(JSONParser *);

static Item *parseObj(JSONParser *);
static bool parseObjErrorHelper(JSONParser *);

static Item *parseNumber(JSONParser *);

static bool isCharInString(const char *, char);

extern JSONParser *JSONParserInit(FILE *file_ptr)
{
    JSONParser *parser = malloc(sizeof(JSONParser));
    if (parser == NULL)
    {
        errno = ENOMEM;
        return NULL;
    }

    parser->input_error = false;
    parser->memory_error = false;
    parser->error_message = NULL;
    parser->lexer = JSONLexerInit(file_ptr);
    parser->list_nested = 0;
    parser->obj_nested = 0;
    parser->current_token = NULL;
    parser->peek_token = NULL;

    nextJSONToken(parser);

    return parser;
}

extern void JSONParserFree(JSONParser *parser)
{
    if (parser != NULL)
    {
        if (parser->lexer != NULL)
        {
            JSONLexerFree(parser->lexer);
        }
        if (parser->current_token != NULL)
        {
            JSONTokenFree(parser->current_token);
        }
        if (parser->peek_token != NULL)
        {
            JSONTokenFree(parser->peek_token);
        }
        free(parser);
    }
}

extern void JSONParserPrintError(JSONParser *parser)
{
    if (parser->current_token != NULL)
    {
        JSONTokenPrint(parser->current_token, false);
    }
    if (parser->input_error == true)
    {
        if (parser->error_message != NULL)
        {
            printf("[ERROR]: %s\n", parser->error_message);
        }
    }
}

static void nextJSONToken(JSONParser *parser)
{
    if (parser == NULL)
    {
        return;
    }
    // JSONTokenPrint(parser->current_token, true);
    JSONTokenFree(parser->current_token);
    parser->current_token = parser->peek_token;
    if (parser->current_token != NULL)
    {
        if (parser->current_token->type == JSONTokenOpenBracket)
        {
            parser->list_nested++;
        }
        else if (parser->current_token->type == JSONTokenCloseBracket)
        {
            parser->list_nested--;
        }
        if (parser->current_token->type == JSONTokenOpenCurlyBrace)
        {
            parser->obj_nested++;
        }
        else if (parser->current_token->type == JSONTokenCloseCurlyBrace)
        {
            parser->obj_nested--;
        }
    }
    parser->peek_token = JSONLex(parser->lexer);
}

[[maybe_unused]] static bool parseListErrorHelper(JSONParser *parser)
{
    // printf("%lld\n", parser->list_nested);
    if (parser->input_error == true)
    {
        return true;
    }
    if (parser->current_token->type == JSONTokenIllegal)
    {
        parser->input_error = true;
        parser->error_message = "Illegal token found";
        return true;
    }
    if (parser->peek_token->type == JSONTokenEndStream &&
        parser->current_token->type != JSONTokenCloseBracket)
    {
        parser->input_error = true;
        parser->error_message = "Closing Bracket not found";
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseBracket &&
        parser->peek_token->type != JSONTokenEndStream &&
        parser->peek_token->type != JSONTokenCloseBracket &&
        parser->peek_token->type != JSONTokenCloseCurlyBrace &&
        parser->peek_token->type != JSONTokenComma)
    {
        parser->input_error = true;
        parser->error_message = "Unexpected token after Closing Bracket";
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseBracket &&
        parser->peek_token->type == JSONTokenEndStream &&
        (parser->list_nested != 0 || parser->obj_nested != 0))
    {
        parser->input_error = true;
        parser->error_message = "Invalid JSONToken after Closing Bracket";
        return true;
    }
    if (parser->current_token->type == JSONTokenComma &&
        !IsJSONTokenValueType(parser->peek_token, true))
    {
        parser->input_error = true;
        parser->error_message = "Value expected after comma";
        return true;
    }

    parser->input_error = false;
    parser->error_message = NULL;
    return false;
}

static Item *parseList(JSONParser *parser)
{
    assert(parser->current_token->type == JSONTokenOpenBracket);

    List *list = ListInitDefault();
    if (list == NULL)
    {
        // parser->memory_error = true;
        // parser->error_message = "[ERROR]: not enough memory for creating "
        //                         "DynamicArray inside parseList";
        Log(FATAL, "function: %s line: %d", __FUNCTION__, __LINE__);
        return NULL;
    }
    Item *list_item = ItemInit(list, &SL_COLLECTIONS_TYPE_LIST,
                               &ITEM_VALUE_LIST_DEFAULT_OPERATIONS);

    if (list_item == NULL)
    {
        // parser->memory_error = true;
        // parser->error_message = "[ERROR]: not enough memory for creating "
        //                         "DynamicArray inside parseList";
        Log(FATAL, "function: %s line: %d", __FUNCTION__, __LINE__);
        return NULL;
    }

    // if it is an empty array
    // []
    // just return now
    if (parser->current_token->type == JSONTokenOpenBracket &&
        parser->peek_token->type == JSONTokenCloseBracket)
    {
        nextJSONToken(parser);
        return list_item;
    }
    else
    {
        assert(parser->current_token->type == JSONTokenOpenBracket);
    }
    while (ALWAYS)
    {
        nextJSONToken(parser);
        if (parser->current_token->type == JSONTokenCloseBracket)
        {
            if (parser->peek_token->type == JSONTokenComma)
            {
                nextJSONToken(parser); // skip comma
                break;
            }
            if (parser->peek_token->type == JSONTokenEndStream)
            {
                break;
            }
            if (parser->peek_token->type == JSONTokenCloseCurlyBrace)
            {
                break;
            }
            if (parser->peek_token->type == JSONTokenCloseBracket)
            {
                break;
            }
        }
        if (parser->current_token->type == JSONTokenComma)
        {
            // Log(TRACE, "found a comma, checking if peek token is valud...");
            if (parser->peek_token->type == JSONTokenIllegal ||
                parser->peek_token->type == JSONTokenEndStream ||
                parser->peek_token->type == JSONTokenColon ||
                parser->peek_token->type == JSONTokenComma ||
                parser->peek_token->type == JSONTokenCloseBracket ||
                parser->peek_token->type == JSONTokenCloseCurlyBrace)
            {
                Log(FATAL, "comma is incorrect: %s line:%d", __FUNCTION__,
                    __LINE__);
                ItemFree(list_item);
                // parser->input_error; // parseListErrorHelper writes this
                // value parser->input_error; // parseListErrorHelper writes
                // this value
                return NULL;
            }
            else
            {
                nextJSONToken(parser);
            }
        }

        Item *list_value = parse(parser);
        if (list_value == NULL)
        {
            // JSONTokenPrint(parser->current_token, false);
            JSONTokenPrint(parser->current_token, false);
            JSONTokenPrint(parser->peek_token, false);
            Log(FATAL, "list_value is NULL in function: %s line:%d",
                __FUNCTION__, __LINE__);
            exit(1);
        }
        else
        {
            // Log(TRACE, "adding to the list...");
            ListAddLast(list, list_value);
        }
    }
    return list_item;
}

[[maybe_unused]] static bool parseObjErrorHelper(JSONParser *parser)
{
    if (parser->input_error)
    {
        return true;
    }

    if (parser->current_token->type == JSONTokenIllegal)
    {
        parser->input_error = true;
        parser->error_message = "Illegal token found";
        return true;
    }
    if (parser->peek_token->type == JSONTokenEndStream &&
        parser->current_token->type != JSONTokenCloseCurlyBrace)
    {
        parser->input_error = true;
        parser->error_message = "Closing Brace not found";
        return true;
    }
    if (parser->peek_token->type == JSONTokenEndStream &&
        parser->current_token->type == JSONTokenCloseCurlyBrace &&
        (parser->obj_nested != 0 || parser->list_nested != 0))
    {
        parser->input_error = true;
        parser->error_message = "Unmatch brackets or braces";
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseCurlyBrace &&
        parser->peek_token->type != JSONTokenEndStream &&
        parser->peek_token->type != JSONTokenCloseBracket &&
        parser->peek_token->type != JSONTokenCloseCurlyBrace &&
        parser->peek_token->type != JSONTokenComma)
    {
        parser->input_error = true;
        parser->error_message = "Unexpected token after Closing Brace";
        return true;
    }

    return false;
}

static Item *parseObj(JSONParser *parser)
{
    assert(parser->current_token->type == JSONTokenOpenCurlyBrace);
    if (parser == NULL)
    {
        return NULL;
    }

    // no complex keys in json
    HashMap *map = HashMapInitDefault();
    if (map == NULL)
    {
        Log(FATAL, "not enough memory for creating map inside parseObj");
        return NULL;
    }
    Item *map_item = ItemInit(map, &SL_COLLECTIONS_TYPE_HASHMAP,
                              &ITEM_VALUE_HASHMAP_DEFAULT_OPERATIONS);
    if (map_item == NULL)
    {
        Log(FATAL, "not enough memory for creating map_item inside parseObj");
        return NULL;
    }

    if (parser->current_token->type == JSONTokenOpenCurlyBrace &&
        parser->peek_token->type == JSONTokenCloseCurlyBrace)
    {
        nextJSONToken(parser);
        return map_item;
    }
    else
    {
        assert(parser->current_token->type == JSONTokenOpenCurlyBrace);
    }

    while (ALWAYS)
    {
        nextJSONToken(parser);
        if (parser->current_token->type == JSONTokenComma)
        {
            if (!IsJSONTokenValueType(parser->peek_token, true))
            {
                ItemFree(map_item);
                // parser->input_error = true;
                // parser->error_message = "Object key must be a string";
                Log(ERROR,
                    "when parsing an obj, after a comma there must be a value: "
                    "%d",
                    __LINE__);
                return NULL;
            }
            else
            {
                nextJSONToken(parser);
            }
        }
        // if (parseObjErrorHelper(parser))
        // {
        //     ItemFree(map_item);
        //     // parser->input_error; // parseObjErrorHelper writes this value
        //     // parser->error_message; // parseObjErrorHelper writes this
        //     value return NULL;
        // }

        if (parser->current_token->type == JSONTokenCloseCurlyBrace)
        {
            if (parser->peek_token->type == JSONTokenComma)
            {
                nextJSONToken(parser);
                break;
            }
            if (parser->peek_token->type == JSONTokenCloseCurlyBrace)
            {
                // nextJSONToken(parser);
                break;
            }
            if (parser->peek_token->type == JSONTokenEndStream)
            {
                break;
            }
            if (parser->peek_token->type == JSONTokenCloseBracket)
            {
                break;
            }
        }

        // Log(TRACE, "trying to parse object key...");
        Item *obj_key = parse(parser);
        if (obj_key == NULL)
        {
            JSONTokenPrint(parser->current_token, true);
            JSONTokenPrint(parser->peek_token, true);
            Log(ERROR, "obj_key == NULL line: %d", __LINE__);
            ItemFree(obj_key);
            ItemFree(map_item);
            return NULL;
        }

        if ((obj_key->value == NULL ||
             obj_key->type_id != &SL_COLLECTIONS_TYPE_STRING))
        {
            ItemFree(obj_key);
            ItemFree(map_item);
            // parser->input_error = true;
            // parser->error_message = "Object key must be a string";
            Log(ERROR, "Object key must be a string: %d", __LINE__);
            return NULL;
        }
        else
        {
            nextJSONToken(parser);
            if (parser->current_token->type == JSONTokenColon)
            {
                // Log(TRACE, "Found a JSONTokenColon");
                nextJSONToken(parser); // skip over colon
                if (!IsJSONTokenValueType(parser->current_token, true))
                {
                    ItemFree(obj_key);
                    ItemFree(map_item);
                    parser->input_error = true;
                    parser->error_message =
                        "Invalid JSONToken after colon, expecting value";
                    Log(FATAL,
                        "Invalid JSONToken after colon, expecting value: %d",
                        __LINE__);
                    return NULL;
                }
                else
                {
                    // Log(TRACE,
                    //     "After colon, the next token looks like a legit
                    //     value");
                }
                // Log(TRACE, "Parsing value now...");
                Item *obj_value = parse(parser);
                if (obj_value == NULL)
                {
                    JSONTokenPrint(parser->current_token, false);
                    JSONTokenPrint(parser->peek_token, false);
                    Log(FATAL, "line: %d", __LINE__);
                    exit(1);
                }
                else
                {
                    // Log(TRACE, "inserting into map....");
                    HashMapInsert(map, obj_key->value, obj_value);
                    // ItemFree(obj_key);
                }
            }
            else
            {
                ItemFree(obj_key);
                ItemFree(map_item);
                parser->input_error = true;
                parser->error_message = "Colon not found after key";
                Log(FATAL, "line: %d", __LINE__);
                return NULL;
            }
            ItemFree(obj_key);
        }
    }
    return map_item;
}

static bool isCharInString(const char *input_str, char checker)
{
    while (*input_str != NULL_CHAR)
    {
        if (*input_str == checker)
        {
            return true;
        }
        input_str++;
    }
    return false;
}

static Item *parseNumber(JSONParser *parser)
{
    // ENTER_FUNC_LOG
    assert(parser != NULL);
    assert(parser->current_token->type == JSONTokenNumber);
    // JSONTokenPrint(parser->current_token, true);
    // FIXME:
    // there is an issue here where number such as 1e-2 are actually decimals
    // For now all scientific notation with be made into a floating point
    if (isCharInString(parser->current_token->literal, DOT_CHAR) ||
        isCharInString(parser->current_token->literal, 'e') ||
        isCharInString(parser->current_token->literal, 'E'))
    {
        // Log(TRACE, "found a double number");
        return ItemInit(
            DoubleInit(atof((char *)parser->current_token->literal)),
            &SL_COLLECTIONS_TYPE_DOUBLE, &ITEM_VALUE_DOUBLE_DEFAULT_OPERATIONS);
    }
    else
    {
        // Log(TRACE, "found an integer number");
        return ItemInit(
            IntInit((int)atof((char *)parser->current_token->literal)),
            &SL_COLLECTIONS_TYPE_INT, &ITEM_VALUE_INT_DEFAULT_OPERATIONS);
    }
}

static Item *parse(JSONParser *parser)
{
    if (parser == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    Item *return_value = NULL;

    if (parser->current_token->type == JSONTokenOpenCurlyBrace)
    {
        return_value = parseObj(parser);
    }
    else if (parser->current_token->type == JSONTokenCloseCurlyBrace)
    {
    }
    else if (parser->current_token->type == JSONTokenOpenBracket)
    {
        return_value = parseList(parser);
    }
    else if (parser->current_token->type == JSONTokenCloseBracket)
    {
    }
    else if (parser->current_token->type == JSONTokenString)
    {
        // printf("JSONTokenString\n");
        return_value = ItemInit(StringInit(parser->current_token->literal),
                                &SL_COLLECTIONS_TYPE_STRING,
                                &ITEM_VALUE_STRING_DEFAULT_OPERATIONS);
    }
    else if (parser->current_token->type == JSONTokenNumber)
    {
        // Log(TRACE, "line: %d parser->current_token->type == JSONTokenNumber",
        //     __LINE__);
        return_value = parseNumber(parser);
    }
    else if (parser->current_token->type == JSONTokenBoolTrue)
    {
        return_value = ItemInit(BoolInit(true), &SL_COLLECTIONS_TYPE_BOOL,
                                &ITEM_VALUE_BOOL_DEFAULT_OPERATIONS);
    }
    else if (parser->current_token->type == JSONTokenBoolFalse)
    {
        return_value = ItemInit(BoolInit(false), &SL_COLLECTIONS_TYPE_BOOL,
                                &ITEM_VALUE_BOOL_DEFAULT_OPERATIONS);
    }
    else if (parser->current_token->type == JSONTokenNULL)
    {
        // Log(TRACE, "line: %d parser->current_token->type == JSONTokenNULL",
        //     __LINE__);
        return_value = ItemInit(NullInit(), &SL_COLLECTIONS_TYPE_NULL,
                                &ITEM_VALUE_NULL_DEFAULT_OPERATIONS);
    }
    else if (parser->current_token->type == JSONTokenIllegal)
    {
        exit(100);
    }

    return return_value;
}

#define PRINT_ERROR_LINE_PREFIX_OFFSET 3
#define PRINT_ERROR_LINE_SUFFIX_OFFSET 0

extern void PrintErrorLine(JSONParser *parser)
{
    if (parser == NULL || parser->lexer == NULL ||
        parser->lexer->file_ptr == NULL)
    {
        return;
    }
    return;

    //     char *json_str_iterator = parser->lexer->input +
    //                               parser->current_token->start -
    //                               PRINT_ERROR_LINE_PREFIX_OFFSET;
    //     for (u_int32_t i =
    //              parser->current_token->start -
    //              PRINT_ERROR_LINE_PREFIX_OFFSET;
    //          i < parser->current_token->end + PRINT_ERROR_LINE_SUFFIX_OFFSET;
    //          i++)
    //     {
    //         if (json_str_iterator == NULL || *json_str_iterator == NULL_CHAR)
    //         {
    //             break;
    //         }
    //         printf("%c", *json_str_iterator);
    //         json_str_iterator++;
    //     }
    //     printf("\n");
    //
    //     for (u_int32_t i =
    //              parser->current_token->start -
    //              PRINT_ERROR_LINE_PREFIX_OFFSET;
    //          i < parser->current_token->end + PRINT_ERROR_LINE_SUFFIX_OFFSET;
    //          i++)
    //     {
    //         if (i >= parser->current_token->start)
    //         {
    //             printf("^");
    //         }
    //         else
    //         {
    //             printf(" ");
    //         }
    //     }
    //     printf("\n");
}

extern JSON *JSONParse(JSONParser *parser)
{
    assert(parser != NULL);
    assert(parser->peek_token != NULL &&
           parser->peek_token->type == JSONTokenStartStream);
    nextJSONToken(parser);
    assert(parser->current_token->type == JSONTokenStartStream);
    nextJSONToken(parser);

    JSON *json = parse(parser);
    if (json == NULL)
    {
        // PrintErrorLine(parser);
        JSONParserPrintError(parser);
        JSONParserFree(parser);
        JSONFree(json);
        return NULL;
    }
    JSONParserFree(parser);
    return json;
}
