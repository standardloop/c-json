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

static void nextJSONToken(JSONParser *);
static JSON *parse(JSONParser *);
static Item *parseList(JSONParser *);
static bool parseListErrorHelper(JSONParser *);
static bool parseListLoopChecker(JSONParser *);

static Item *parseObj(JSONParser *);
static bool parseObjErrorHelper(JSONParser *);
static bool parseObjLoopChecker(JSONParser *);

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

static bool parseListErrorHelper(JSONParser *parser)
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

static inline bool parseListLoopChecker(JSONParser *parser)
{
    if (parser->current_token->type == JSONTokenCloseBracket &&
        parser->peek_token->type == JSONTokenComma)
    {
        nextJSONToken(parser); // skip comma
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseBracket &&
        parser->peek_token->type == JSONTokenEndStream)
    {
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseBracket &&
        parser->peek_token->type == JSONTokenCloseCurlyBrace)
    {
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseBracket &&
        parser->peek_token->type == JSONTokenCloseBracket)
    {
        return true;
    }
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
    Item *list_item =
        ItemInit(list, &SL_COLLECTIONS_TYPE_LIST, &ItemValueListOperations);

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
    while (ALWAYS)
    {
        if (parseListLoopChecker(parser))
        {
            break;
        }
        Item *list_value = parse(parser);
        if (parseListErrorHelper(parser))
        {
            ItemFree(list_item);
            // parser->input_error; // parseListErrorHelper writes this value
            // parser->input_error; // parseListErrorHelper writes this value
            return NULL;
        }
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
            ListAddLast(list, list_value);
        }
    }
    return list_item;
}

static bool parseObjErrorHelper(JSONParser *parser)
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

static bool parseObjLoopChecker(JSONParser *parser)
{
    if (parser->current_token->type == JSONTokenCloseCurlyBrace &&
        parser->peek_token->type == JSONTokenComma)
    {
        nextJSONToken(parser);
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseCurlyBrace &&
        parser->peek_token->type == JSONTokenCloseCurlyBrace)
    {
        nextJSONToken(parser);
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseCurlyBrace &&
        parser->peek_token->type == JSONTokenEndStream)
    {
        return true;
    }
    if (parser->current_token->type == JSONTokenCloseCurlyBrace &&
        parser->peek_token->type == JSONTokenCloseBracket)
    {
        return true;
    }
    return false;
}

static Item *parseObj(JSONParser *parser)
{
    if (parser == NULL)
    {
        return NULL;
    }

    HashMap *map = HashMapInitDefault();
    if (map == NULL)
    {
        parser->memory_error = true;
        parser->error_message = "[ERROR]: not enough memory for creating "
                                "JSONHashMap inside parseObj";
        return NULL;
    }
    Item *map_item = ItemInit(map, &SL_COLLECTIONS_TYPE_HASHMAP,
                              &ItemValueHashMapOperations);
    if (map_item == NULL)
    {
        parser->memory_error = true;
        parser->error_message = "[ERROR]: not enough memory for creating "
                                "JSONHashMap inside parseObj";
        return NULL;
    }

    while (ALWAYS)
    {
        if (parseObjErrorHelper(parser))
        {
            ItemFree(map_item);
            // parser->input_error; // parseObjErrorHelper writes this value
            // parser->error_message; // parseObjErrorHelper writes this value
            return NULL;
        }

        if (parseObjLoopChecker(parser))
        {
            break;
        }

        Item *obj_key = parse(parser);
        if (obj_key != NULL &&
            (obj_key->value == NULL ||
             obj_key->type_id != &SL_COLLECTIONS_TYPE_STRING))
        {
            ItemFree(obj_key);
            ItemFree(map_item);
            parser->input_error = true;
            parser->error_message = "Object key must be a string";
            return NULL;
        }
        // FIXME, maybe just else?
        if (obj_key != NULL && obj_key->value != NULL)
        {
            if (parser->peek_token->type == JSONTokenColon)
            {
                // printf("[JOSH]: %s\n", (char *)obj_key->value);
                nextJSONToken(parser); // skip over colon
                if (!IsJSONTokenValueType(parser->peek_token, true))
                {
                    ItemFree(obj_key);
                    ItemFree(map_item);
                    parser->input_error = true;
                    parser->error_message =
                        "Invalid JSONToken after colon, expecting value";
                    return NULL;
                }
                Item *obj_value = parse(parser);
                if (obj_value == NULL)
                {
                    // JSONTokenPrint(parser->current_token, false);
                    // JSONTokenPrint(parser->peek_token, false);
                    printf("FIXME\n");
                    printf("this should never be NULL\n");
                }
                else
                {
                    HashMapInsert(map,
                                  HashMapItemInit(obj_key->value, obj_value));
                }
            }
            else
            {
                ItemFree(obj_key);
                ItemFree(map_item);
                parser->input_error = true;
                parser->error_message = "Colon not found after key";
                return NULL;
            }
            free(obj_key);
        }
    }
    return map_item;
}

// // Can this be combined with JSONValueInit?
// static JSONValue *initQuickJSONValue(enum JSONValueType value_type, void
// *value)
// {
//     JSONValue *json_value = malloc(sizeof(JSONValue));
//     if (json_value == NULL)
//     {
//         return NULL;
//     }
//     if (value_type == JSONSTRING_t)
//     {
//         json_value->str = value;
//     }
//     else if (value_type == JSONNULL_t)
//     {
//         free(value);
//     }
//     else if (value_type == JSONBOOL_t)
//     {
//         bool *new_bool = malloc(sizeof(bool));
//         if (((char *)value)[0] == 't')
//         {
//             *new_bool = true;
//         }
//         else
//         {
//             *new_bool = false;
//         }
//         json_value->boolean = new_bool;
//         free(value);
//     }
//     else if (value_type == JSONNUMBER_DOUBLE_t)
//     {
//         double *new_double = malloc(sizeof(double));
//         *new_double = atof((char *)value);
//         json_value->num_double = new_double;
//         free(value);
//     }
//     else if (value_type == JSONNUMBER_INT_t)
//     {
//         int64_t *new_int = malloc(sizeof(int64_t));
//         *new_int = (int64_t)atof((char *)value);
//         json_value->num_int = new_int;
//         free(value);
//     }
//     else
//     {
//         // json_value->value = NULL;
//         // free(value); // FIXME
//     }
//     json_value->value_type = value_type;
//     return json_value;
// }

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
    if (parser == NULL)
    {
        return NULL;
    }
    // FIXME:
    // there is an issue here where number such as 1e-2 are actually decimals
    // For now all scientific notation with be made into a floating point
    if (isCharInString(parser->current_token->literal, DOT_CHAR) ||
        isCharInString(parser->current_token->literal, 'e') ||
        isCharInString(parser->current_token->literal, 'E'))
    {
        char *value = parser->current_token->literal;
        double *new_double = malloc(sizeof(double));
        *new_double = atof((char *)value);

        free(value);
        return ItemInit(new_double, &SL_COLLECTIONS_TYPE_DOUBLE,
                        &ItemValueDoubleOperations);
    }
    else
    {
        char *value = parser->current_token->literal;
        int *new_int = malloc(sizeof(int));
        *new_int = (int)atof((char *)value);
        free(value);
        return ItemInit(new_int, &SL_COLLECTIONS_TYPE_INT,
                        &ItemValueIntOperations);
    }
}

static Item *parse(JSONParser *parser)
{
    if (parser == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    nextJSONToken(parser);
    Item *return_value = NULL;

    if (parser->current_token->type == JSONTokenOpenCurlyBrace)
    {
        // printf("Parsing Object!\n");
        // parser->obj_nested++;
        return_value = parseObj(parser);
    }
    else if (parser->current_token->type == JSONTokenCloseCurlyBrace)
    {
        // printf("found a JSONTokenCloseBracket\n");
        // parser->obj_nested--;
    }
    else if (parser->current_token->type == JSONTokenOpenBracket)
    {
        // printf("Parsing List!\n");
        // parser->list_nested++;
        // JSONTokenPrint(parser->peek_token, false);
        return_value = parseList(parser);
    }
    else if (parser->current_token->type == JSONTokenCloseBracket)
    {
        // printf("found a JSONTokenCloseBracket\n");
        // parser->list_nested--;
    }
    else if (parser->current_token->type == JSONTokenString)
    {
        // printf("JSONTokenString\n");
        return_value =
            ItemInit(parser->current_token->literal,
                     &SL_COLLECTIONS_TYPE_STRING, &ItemValueStringOperations);
    }
    else if (parser->current_token->type == JSONTokenNumber)
    {
        return_value = parseNumber(parser);
    }
    else if (parser->current_token->type == JSONTokenBoolTrue)
    {
        return_value = ItemInit(BoolInit(true), &SL_COLLECTIONS_TYPE_BOOL,
                                &ItemValueBoolOperations);
    }
    else if (parser->current_token->type == JSONTokenBoolFalse)
    {
        return_value = ItemInit(BoolInit(false), &SL_COLLECTIONS_TYPE_BOOL,
                                &ItemValueBoolOperations);
    }
    else if (parser->current_token->type == JSONTokenNULL)
    {
        // printf("test\n");
        return_value = ItemInit(NullInit(), &SL_COLLECTIONS_TYPE_NULL,
                                &ItemValueNullOperations);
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

    JSON *json = parse(parser);
    if (json == NULL)
    {
        PrintErrorLine(parser);
        JSONParserPrintError(parser);
        JSONParserFree(parser);
        JSONFree(json);
        return NULL;
    }
    JSONParserFree(parser);
    return json;
}
