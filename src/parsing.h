#pragma once

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "utils/containers.h"
#include "command.h"

#ifdef PARSER_DEBUG
#include <assert.h>
#include <stdio.h>
#endif

#ifndef PARSER_DEBUG
#define REQUIRED(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (g_parse_result != PARSE_RESULT_FOUND) {                                  \
    break;                                                                     \
  }
#else
#define REQUIRED(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (g_parse_result != PARSE_RESULT_FOUND) {                                  \
    printf("Error while parsing REQUIRED field: %s\n",                         \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                             \
  }
#endif

#ifndef PARSER_DEBUG
#define OPTIONAL(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (g_parse_result != PARSE_RESULT_FOUND &&                                  \
      g_parse_result != PARSE_RESULT_END_OF_LINE) {                            \
    break;                                                                     \
  }
#else
#define OPTIONAL(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (g_parse_result != PARSE_RESULT_FOUND &&                                  \
      g_parse_result != PARSE_RESULT_END_OF_LINE) {                            \
    printf("Error while parsing OPTIONAL field: %s\n",                         \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                             \
  }
#endif

#ifndef PARSER_DEBUG
#define BEGIN(line)                                                            \
  g_parse_result = parse_begin(line);                                          \
  if (g_parse_result != PARSE_RESULT_PARSER_READY) {                           \
    break;                                                                     \
  }
#else
#define BEGIN(line)                                                            \
  g_parse_result = parse_begin(line);                                          \
  if (g_parse_result != PARSE_RESULT_PARSER_READY) {                           \
    printf("Error starting line parse: %s\n",                                  \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                             \
  }
#endif

#ifndef PARSER_DEBUG
#define FINISH()                                                               \
  g_parse_result = parse_finish();                                             \
  if (g_parse_result != PARSE_RESULT_PARSER_FINISHED) {                        \
    break;                                                                     \
  }
#else
#define FINISH()                                                               \
  g_parse_result = parse_finish();                                             \
  if (g_parse_result != PARSE_RESULT_PARSER_FINISHED) {                        \
    printf("Error finishing line parse: %s\n",                                 \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                             \
  }
#endif

#define ALLOC_RESPONSE(result, struct_response, free_fn)                       \
  result->response = calloc(1, sizeof(struct_response));                       \
  if (result->response == NULL) {                                              \
    g_parse_result = PARSE_RESULT_OUT_OF_MEMORY;                               \
    break;                                                                     \
  }                                                                            \
  result->free_response = free_fn;

#define STR(response, field_name)                                              \
  get_string(&response->field_name, "field_name")
#define INT(response, field_name) get_int(&response->field_name, "field_name")
#define INT_HEX(response, field_name)                                          \
  get_int_hex(&response->field_name, "field_name")

extern const char *ParseResult_messages[];
extern enum ParseResult g_parse_result;

enum ParseResult {
  PARSE_RESULT_OK,
  PARSE_RESULT_FOUND,
  PARSE_RESULT_FAILED_TO_PARSE_INT,
  PARSE_RESULT_END_OF_LINE,
  PARSE_RESULT_FIELD_NOT_SET,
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

enum ParseResult get_string(struct field *field, const char *field_name);
enum ParseResult get_int(struct field *field, const char *field_name);
enum ParseResult get_int_hex(struct field *field, const char *field_name);

size_t get_token_count(const char *str);
