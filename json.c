#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <standardloop/collections.h>
#include <standardloop/logger.h>
#include <standardloop/util.h>

#include "./json.h"

extern JSON *JSONFromFile(char *file_name)
{
    // Log(TRACE, "%s with args file_name: %s", __FUNCTION__, file_name);
    FILE *file_ptr = fopen(file_name, "rb");
    if (file_ptr == NULL)
    {
        Log(ERROR, "file_ptr is NULL in %s", __FUNCTION__);
        return NULL;
    }
    // Log(TRACE, "%s", __FUNCTION__);
    if (file_ptr == NULL)
    {
        return NULL;
    }
    JSONParser *parser = JSONParserInit(file_ptr);
    if (parser == NULL)
    {
        return NULL;
    }

    JSON *json = JSONParse(parser);
    fclose(file_ptr);

    return json;
}

extern char *JSONToString(JSON *json)
{
    if (json == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    return ItemToString(json);
}

extern void JSONFree(JSON *json)
{
    if (json != NULL)
    {
        ItemFree(json);
    }
}

extern void JSONPrint(JSON *json)
{
    if (json != NULL)
    {
        ItemPrint(json);
    }
}

extern JSON *StringToJSON(char *input_str, size_t input_str_len)
{
    if (input_str == NULL)
    {
        errno = EINVAL;
        return NULL;
    }
    FILE *file_ptr = fmemopen((void *)input_str,
                              input_str_len == 0 ? 1 : input_str_len, "rb");
    JSONParser *parser = JSONParserInit(file_ptr);
    if (parser == NULL)
    {
        return NULL;
    }
    JSON *json = JSONParse(parser);
    fclose(file_ptr);
    if (json == NULL)
    {
        // need to differentitate between parsing error because JSON is invalid
        // or if we ran out of memory trying to parse it.
        return NULL;
    }

    return json;
}
