# API Reference

## Classes

| Name                        | Description |
| --------------------------- | ----------- |
| [`JSONLexer`](#jsonlexer)   |             |
| [`JSONToken`](#jsontoken)   |             |
| [`JSONParser`](#jsonparser) |             |

## Macros

---

### NULL_CHAR_STRING

```cpp
#define NULL_CHAR_STRING "\0"
```

---

### JSON_TOKEN_OPEN_CURLY_BRACE_STRING

```cpp
#define JSON_TOKEN_OPEN_CURLY_BRACE_STRING "{"
```

---

### JSON_TOKEN_CLOSE_CURLY_BRACE_STRING

```cpp
#define JSON_TOKEN_CLOSE_CURLY_BRACE_STRING "}"
```

---

### JSON_TOKEN_OPEN_BRACKET_STRING

```cpp
#define JSON_TOKEN_OPEN_BRACKET_STRING "["
```

---

### JSON_TOKEN_CLOSE_BRACKET_STRING

```cpp
#define JSON_TOKEN_CLOSE_BRACKET_STRING "]"
```

---

### JSON_TOKEN_COLON_STRING

```cpp
#define JSON_TOKEN_COLON_STRING ":"
```

---

### JSON_TOKEN_COMMA_STRING

```cpp
#define JSON_TOKEN_COMMA_STRING ","
```

---

### SL_JSON_CHUNK_SIZE

```cpp
#define SL_JSON_CHUNK_SIZE 4096
```

---

### SL_JSON_BUFFER_SIZE

```cpp
#define SL_JSON_BUFFER_SIZE (SL_JSON_CHUNK_SIZE * 2)
```

## Enumerations

---

### JSONTokenType

```cpp
enum JSONTokenType
```

| Value                      | Description |
| -------------------------- | ----------- |
| `JSONTokenStartStream`     |             |
| `JSONTokenEndStream`       |             |
| `JSONTokenColon`           |             |
| `JSONTokenOpenCurlyBrace`  |             |
| `JSONTokenCloseCurlyBrace` |             |
| `JSONTokenOpenBracket`     |             |
| `JSONTokenCloseBracket`    |             |
| `JSONTokenComma`           |             |
| `JSONTokenString`          |             |
| `JSONTokenNumber`          |             |
| `JSONTokenBoolTrue`        |             |
| `JSONTokenBoolFalse`       |             |
| `JSONTokenNULL`            |             |
| `JSONTokenIllegal`         |             |

---

### JSONLexerState

```cpp
enum JSONLexerState
```

| Value                       | Description |
| --------------------------- | ----------- |
| `JSONLexerStateStartStream` |             |
| `JSONLexerStateNormal`      |             |
| `JSONLexerStateFoundEOF`    |             |

## Typedefs

---

### JSON

```cpp
using JSON = Item
```

## Functions

---

### JSONInit

```cpp
JSON * JSONInit()
```

---

### JSONFree

```cpp
void JSONFree(JSON * json)
```

---

### JSONPrint

```cpp
void JSONPrint(JSON * json)
```

---

### StringToJSON

```cpp
JSON * StringToJSON(char * input_str, size_t input_str_len)
```

---

### JSONFromFile

```cpp
JSON * JSONFromFile(char * file_name)
```

---

### JSONToString

```cpp
char * JSONToString(JSON * json)
```

---

### JSONLexerInit

```cpp
JSONLexer * JSONLexerInit(FILE * file_ptr)
```

---

### JSONLexerFree

```cpp
void JSONLexerFree(JSONLexer *)
```

---

### JSONLex

```cpp
JSONToken * JSONLex(JSONLexer *)
```

---

### JSONTokenPrint

```cpp
void JSONTokenPrint(JSONToken *, bool)
```

---

### JSONTokenFree

```cpp
void JSONTokenFree(JSONToken *)
```

---

### IsJSONTokenValueType

```cpp
bool IsJSONTokenValueType(JSONToken *, bool)
```

---

### JSONTokenInit

```cpp
JSONToken * JSONTokenInit(enum JSONTokenType, u_int32_t, u_int32_t, u_int32_t, char *)
```

---

### JSONParserInit

```cpp
JSONParser * JSONParserInit(FILE * file_ptr)
```

---

### PrintJSONParserError

```cpp
void PrintJSONParserError(JSONParser *)
```

---

### JSONParserFree

```cpp
void JSONParserFree(JSONParser *)
```

---

### PrintJSONParserErrorLine

```cpp
void PrintJSONParserErrorLine(JSONParser *)
```

---

### JSONParse

```cpp
JSON * JSONParse(JSONParser *)
```

## JSONLexer

```cpp
struct JSONLexer
```

### Public Attributes

| Return                | Name                                  | Description |
| --------------------- | ------------------------------------- | ----------- |
| `FILE *`              | [`file_ptr`](#file_ptr)               |             |
| `char`                | [`buffer`](#buffer)                   |             |
| `size_t`              | [`cursor`](#cursor)                   |             |
| `size_t`              | [`bytes_in_buffer`](#bytes_in_buffer) |             |
| `u_int32_t`           | [`line`](#line)                       |             |
| `char`                | [`current_char`](#current_char)       |             |
| `bool`                | [`eof_reached`](#eof_reached)         |             |
| `Stack *`             | [`obj_list_stack`](#obj_list_stack)   |             |
| `enum JSONLexerState` | [`state`](#state)                     |             |

---

#### file_ptr

```cpp
FILE * file_ptr
```

---

#### buffer

```cpp
char buffer[SL_JSON_BUFFER_SIZE]
```

---

#### cursor

```cpp
size_t cursor
```

---

#### bytes_in_buffer

```cpp
size_t bytes_in_buffer
```

---

#### line

```cpp
u_int32_t line
```

---

#### current_char

```cpp
char current_char
```

---

#### eof_reached

```cpp
bool eof_reached
```

---

#### obj_list_stack

```cpp
Stack * obj_list_stack
```

---

#### state

```cpp
enum JSONLexerState state
```

## JSONToken

```cpp
struct JSONToken
```

### Public Attributes

| Return               | Name                  | Description |
| -------------------- | --------------------- | ----------- |
| `enum JSONTokenType` | [`type`](#type)       |             |
| `u_int32_t`          | [`start`](#start)     |             |
| `u_int32_t`          | [`end`](#end)         |             |
| `u_int32_t`          | [`line`](#line-1)     |             |
| `char *`             | [`literal`](#literal) |             |

---

#### type

```cpp
enum JSONTokenType type
```

---

#### start

```cpp
u_int32_t start
```

---

#### end

```cpp
u_int32_t end
```

---

#### line

```cpp
u_int32_t line
```

---

#### literal

```cpp
char * literal
```

## JSONParser

```cpp
struct JSONParser
```

### Public Attributes

| Return        | Name                              | Description |
| ------------- | --------------------------------- | ----------- |
| `JSONLexer *` | [`lexer`](#lexer)                 |             |
| `JSONToken *` | [`current_token`](#current_token) |             |
| `JSONToken *` | [`peek_token`](#peek_token)       |             |
| `bool`        | [`input_error`](#input_error)     |             |
| `bool`        | [`memory_error`](#memory_error)   |             |
| `char *`      | [`error_message`](#error_message) |             |
| `int64_t`     | [`list_nested`](#list_nested)     |             |
| `int64_t`     | [`obj_nested`](#obj_nested)       |             |

---

#### lexer

```cpp
JSONLexer * lexer
```

---

#### current_token

```cpp
JSONToken * current_token
```

---

#### peek_token

```cpp
JSONToken * peek_token
```

---

#### input_error

```cpp
bool input_error
```

---

#### memory_error

```cpp
bool memory_error
```

---

#### error_message

```cpp
char * error_message
```

---

#### list_nested

```cpp
int64_t list_nested
```

---

#### obj_nested

```cpp
int64_t obj_nested
```
