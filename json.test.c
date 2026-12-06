#include <standardloop/collections.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./json.h"

static void testJSONOnlyArray()
{
    JSON *json = JSONFromFile("./testfiles/only/array.json");
    TestCaseVerify(true, "ensure only array returns non null json",
                   json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a list",
                   json->type_id == &SL_COLLECTIONS_TYPE_LIST);
    TestCaseVerify(true, "ensure returned JSON list has a zero length",
                   ((List *)(json->value))->size == 0);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyBoolTrue()
{
    JSON *json = JSONFromFile("./testfiles/only/bool-true.json");
    TestCaseVerify(true, "ensure only json bool returns non null",
                   json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a bool",
                   json->type_id == &SL_COLLECTIONS_TYPE_BOOL);

    TestCaseVerify(true, "ensure returned JSON bool is of value true",
                   *(bool *)(json->value) == true);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyBoolFalse()
{
    JSON *json = JSONFromFile("./testfiles/only/bool-false.json");
    TestCaseVerify(true, "ensure only json bool returns non null",
                   json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a bool",
                   json->type_id == &SL_COLLECTIONS_TYPE_BOOL);

    TestCaseVerify(true, "ensure returned JSON bool is of value false",
                   *(bool *)(json->value) == false);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyNull()
{
    JSON *json = JSONFromFile("./testfiles/only/null.json");
    TestCaseVerify(true, "ensure only json null returns non null",
                   json != NULL);
    TestCaseVerify(true, "ensure returned JSON is type null",
                   json->type_id == &SL_COLLECTIONS_TYPE_NULL);
    TestCaseVerify(true, "ensure returned JSON value is NULL",
                   json->value == NULL);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyNumberInt()
{
    JSON *json = JSONFromFile("./testfiles/only/number-int.json");
    TestCaseVerify(true, "ensure only json int returns non null", json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a int",
                   json->type_id == &SL_COLLECTIONS_TYPE_INT);

    TestCaseVerify(true, "ensure returned JSON int is of value 1",
                   *(int *)(json->value) == 1);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyNumberFloat()
{
    JSON *json = JSONFromFile("./testfiles/only/number-float.json");
    TestCaseVerify(true, "ensure only json float returns non null",
                   json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a double",
                   json->type_id == &SL_COLLECTIONS_TYPE_DOUBLE);

    TestCaseVerify(true, "ensure returned JSON double is of value 1.1",
                   *(double *)(json->value) == 1.1);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyObject()
{
    JSON *json = JSONFromFile("./testfiles/only/object.json");
    TestCaseVerify(true, "ensure only obj returns non null json", json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a hashmap",
                   json->type_id == &SL_COLLECTIONS_TYPE_HASHMAP);
    TestCaseVerify(true, "ensure returned JSON hashmap has zero entries",
                   ((HashMap *)(json->value))->size == 0);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnlyString()
{
    JSON *json = JSONFromFile("./testfiles/only/string.json");
    TestCaseVerify(true, "ensure only json string returns non null",
                   json != NULL);
    TestCaseVerify(true, "ensure the JSON value is not NULL",
                   json->value != NULL);
    TestCaseVerify(true, "ensure returned JSON is a double",
                   json->type_id == &SL_COLLECTIONS_TYPE_STRING);

    TestCaseVerify(true, "ensure returned JSON double is of value \"hello\"",
                   strcmp(json->value, "hello") == 0);
    // JSONPrint(json);
    JSONFree(json);
}

static void testJSONOnly()
{
    testJSONOnlyArray();
    testJSONOnlyBoolTrue();
    testJSONOnlyBoolFalse();
    testJSONOnlyNull();
    testJSONOnlyNumberFloat();
    testJSONOnlyNumberInt();
    testJSONOnlyObject();
    testJSONOnlyString();
}

[[maybe_unused]] static void testPlayground()
{
    JSON *json = JSONFromFile("./testfiles/playground-large.json");
    JSONPrint(json);
    JSONFree(json);

    // JSON *json = JSONFromFile("./testfiles/playground-large.json");
    // char *str = JSONToString(json);
    // StringPrint(str);
    // // JSONPrint(json);
    // JSONFree(json);
    // free(str);
}

extern void TestJSON()
{
    testJSONOnly();
    // testPlayground();
}
