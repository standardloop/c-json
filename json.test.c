#include <standardloop/collections.h>
#include <standardloop/testing.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./json.h"

[[maybe_unused]] static void testJSONSimple()
{
    //     JSONValue *json_v = JSONValueInit(JSONSTRING_t, strdup("testing"));
    //     TestCaseVerify(true, "Ensure JSONValueInit returns a non null value",
    //                    json_v != NULL);
    //     TestCaseVerify(true, "Ensure JSONValue is has a json value type of
    //     string",
    //                    json_v->value_type == JSONSTRING_t);
    //     TestCaseVerify(true, "Ensure JSONValue str is not NULL",
    //                    json_v->str != NULL);
    //     TestCaseVerify(true, "Ensure JSONValue str is equal to the testing
    //     string",
    //                    strcmp(json_v->str, "testing") == 0);
    //
    //     Item *json_item = ItemInit(json_v, &ItemValueJSONValueOperations);
    //     TestCaseVerify(true, "Ensure Item *json_item is not NULL",
    //                    json_item != NULL);
    //
    //     JSON *json = JSONInit();
    //     TestCaseVerify(true, "Ensure JSONInit returns a non NULL pointer",
    //                    json != NULL);
    //
    //     json->root = json_item;
    //
    //     JSONFree(json);
    //     // ---
    //
    //     JSON *json_2 = JSONInit();
    //     TestCaseVerify(true, "Ensure JSONInit returns a non NULL pointer",
    //                    json_2 != NULL);
    //     json_2->root = ItemInit(JSONValueInit(JSONOBJ_t,
    //     HashMapInitDefault()),
    //                             &ItemValueJSONValueOperations);
    //
    //     TestCaseVerify(true, "Ensure json_2->root is not NULL",
    //                    json_2->root != NULL);
    //     JSONFree(json_2);
}

[[maybe_unused]] static void testJSONInit()
{
    // // printf("testJSONInit\n");
    // JSON *test = JSONInit();
    // TestCaseVerify(true, "Ensure JSONInit returns a non NULL pointer",
    //                test != NULL);
    // TestCaseVerify(true,
    //                "Ensure JSON * test->root is NULL because it shouldn't "
    //                "have be initialized",
    //                test->root == NULL);
    // JSONFree(test);
}

[[maybe_unused]] static void testStringToJSON()
{
    //     // printf("testStringToJSON\n");
    //     // test 1
    //     char *test_string = "[]";
    //     JSON *test_json = NULL;
    //
    //     test_json = StringToJSON("[]");
    //     TestCaseVerify(true,
    //                    "ensure StringToJSON(\"[]\") returns a non NULL
    //                    pointer", test_json != NULL);
    //     TestCaseVerify(
    //         true,
    //         "ensure the root value of the pointer has a value type of
    //         JSONLIST_t", JSONGetRoot(test_json)->value_type == JSONLIST_t);
    //     JSONFree(test_json);
    //
    //     // test 2
    //     test_string = "{}";
    //     test_json = NULL;
    //
    //     test_json = StringToJSON(test_string);
    //     TestCaseVerify(true, "ensure StringToJSON(\"{}\") returns a non NULL
    //     ptr",
    //                    test_json != NULL);
    //     TestCaseVerify(
    //         true,
    //         "ensure the root value of the pointer has a value type of
    //         JSONOBJ_t", JSONGetRoot(test_json)->value_type == JSONOBJ_t);
    //     JSONFree(test_json);
    //
    //     // -
    //     test_string = "\"test\"";
    //     test_json = NULL;
    //
    //     test_json = StringToJSON(test_string);
    //     TestCaseVerify(true,
    //                    "ensure StringToJSON(\"test\") returns a non NULL ptr
    //                    ", test_json != NULL);
    //     TestCaseVerify(
    //         true,
    //         "ensure the root value of the pointer has a value type of
    //         JSONSTRING_t", test_json != NULL &&
    //             JSONGetRoot(test_json)->value_type == JSONSTRING_t);
    //     JSONFree(test_json);
    //
    //     // -
    //     test_string = "{\"foo\": \"bar\", \"bar\": \"foo\"}";
    //     test_json = NULL;
    //
    //     test_json = StringToJSON(test_string);
    //     TestCaseVerify(true,
    //                    "ensure StringToJSON(\"{\"foo\": \"bar\", \"bar\": "
    //                    "\"foo\"}\") returns a non NULL ptr",
    //                    test_json != NULL);
    //     TestCaseVerify(
    //         true,
    //         "ensure the root value of the pointer has a value type of
    //         JSONOBJ_t", JSONGetRoot(test_json)->value_type == JSONOBJ_t);
    //     JSONFree(test_json);
}

[[maybe_unused]] static void testJSONFromFile()
{
    //     // printf("testJSONFromFile\n");
    //     JSON *test = NULL;
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-array.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "", JSONGetRoot(test)->value_type ==
    //     JSONLIST_t);
    //
    //     JSONFree(test);
    //     test = NULL;
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-obj.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "", JSONGetRoot(test)->value_type == JSONOBJ_t);
    //
    //     JSONFree(test);
    //     test = NULL;
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-bool.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "", JSONGetRoot(test)->value_type ==
    //     JSONBOOL_t);
    //
    //     JSONFree(test);
    //     test = NULL;
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-double.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "",
    //                    JSONGetRoot(test)->value_type == JSONNUMBER_DOUBLE_t);
    //
    //     JSONFree(test);
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-int.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "", JSONGetRoot(test)->value_type ==
    //     JSONNUMBER_INT_t);
    //
    //     JSONFree(test);
    //     test = NULL;
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-int.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "", JSONGetRoot(test)->value_type ==
    //     JSONNUMBER_INT_t);
    //
    //     JSONFree(test);
    //     test = NULL;
    //
    //     // ------------------------------------------------------------
    //     test = JSONFromFile("./testfiles/simple/simple-int.json");
    //     TestCaseVerify(true, "", test != NULL);
    //     TestCaseVerify(true, "", JSONGetRoot(test)->value_type ==
    //     JSONNUMBER_INT_t);
    //
    //     JSONFree(test);
    //     test = NULL;
}

[[maybe_unused]] static void testJSONOnlyArray()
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

[[maybe_unused]] static void testJSONOnlyBoolTrue()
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

[[maybe_unused]] static void testJSONOnlyBoolFalse()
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

[[maybe_unused]] static void testJSONOnlyNull()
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

[[maybe_unused]] static void testJSONOnlyNumberInt()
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

[[maybe_unused]] static void testJSONOnlyNumberFloat()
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

[[maybe_unused]] static void testJSONOnlyObject()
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

[[maybe_unused]] static void testJSONOnlyString()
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
    JSON *json = JSONFromFile("./testfiles/playground.json");
    JSONPrint(json);
    JSONFree(json);
}

extern void TestJSON()
{
    // testJSONSimple();
    // testJSONInit();
    // testStringToJSON();
    // testJSONFromFile();
    testJSONOnly();
    // testPlayground();
}
