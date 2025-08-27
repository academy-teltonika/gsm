#pragma once

#include <stdbool.h>

#define REQUIRED(parse_fn)                                                     \
  {                                                                            \
    enum ParseResult res = parse_fn;                                           \
    if (res != PARSE_RESULT_FOUND) {                                           \
      printf("Error while parsing REQUIRED field: %s\n",                       \
             ParseResult_debug_messages[res]);                                 \
      assert(false);                                                           \
    };                                                                         \
  }
#define OPTIONAL(parse_fn)                                                     \
  {                                                                            \
    enum ParseResult res = parse_fn;                                           \
    if (res != PARSE_RESULT_FOUND && res != PARSE_RESULT_END_OF_LINE) {        \
      printf("Error while parsing OPTIONAL field: %s\n",                       \
             ParseResult_debug_messages[_parse_result]);                       \
      assert(false);                                                           \
    };                                                                         \
  }
#define BEGIN(line)                                                            \
  {                                                                            \
    enum ParseResult res = parse_begin(line);                                  \
    if (res != PARSE_RESULT_PARSER_READY) {                                    \
      printf("Error while beginning line parse: %s\n",                         \
             ParseResult_debug_messages[res]);                                 \
      assert(false);                                                           \
    };                                                                         \
  }
#define FINISH()                                                               \
  {                                                                            \
    enum ParseResult res = parse_finish();                                     \
    if (res != PARSE_RESULT_PARSER_FINISHED) {                                 \
      printf("Error at end of line parse: %s\n",                               \
             ParseResult_debug_messages[res]);                                 \
      assert(false);                                                           \
    };                                                                         \
  }

extern const char *ParseResult_debug_messages[];

enum ParseResult {
  PARSE_RESULT_FOUND,
  PARSE_RESULT_FAILED_TO_PARSE_INT,
  PARSE_RESULT_END_OF_LINE,
  PARSE_RESULT_VALUE_NOT_SET,
  PARSE_RESULT_OUT_OF_MEMORY,
  PARSE_RESULT_FIELD_TOO_LONG,
  PARSE_RESULT_LINE_NOT_EMPTY_AT_START_OF_PARSE,
  PARSE_RESULT_LINE_NOT_EMPTY_AT_END_OF_PARSE,
  PARSE_RESULT_PARSER_READY,
  PARSE_RESULT_PARSER_FINISHED,
};

enum ParseResult parse_begin(char *line);
enum ParseResult parse_finish();

enum ParseResult skip_string();
enum ParseResult skip_int(); 

enum ParseResult get_string(char **value);
enum ParseResult get_int(int *value);
enum ParseResult get_int_hex(int *value);

