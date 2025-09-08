#pragma once

#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef PARSER_DEBUG
#include <assert.h>
#include <stdio.h>
#endif

#include "command.h"
#include "parse_result.h"
#include "at_commands.h"


extern const char *ParseResult_messages[];
extern enum ParseResult g_parse_result;

enum ParseResult parse_begin(char *line);
enum ParseResult parse_finish();

enum ParseResult check_response(const char *header);
enum ParseResult check_string(const char *str, const char *delimiters);
enum ParseResult skip_string();
enum ParseResult skip_int();

enum ParseResult get_string(struct Field *field, const char *field_name);
enum ParseResult get_int(struct Field *field, const char *field_name);
enum ParseResult get_int_hex(struct Field *field, const char *field_name);

size_t get_token_count(const char *str);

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
    if (!(g_parse_result == PARSE_RESULT_FOUND_RESULT_OK ||                    \
          g_parse_result == PARSE_RESULT_FOUND_RESULT_ERR)) {                  \
      printf("Error while parsing REQUIRED field: %s\n",                       \
             ParseResult_messages[g_parse_result]);                            \
      assert(false);                                                           \
    }                                                                          \
    break;                                                                     \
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
    if (!(g_parse_result == PARSE_RESULT_FOUND_RESULT_OK ||                    \
          g_parse_result == PARSE_RESULT_FOUND_RESULT_ERR)) {                  \
      printf("Error while parsing OPTIONAL field: %s\n",                       \
             ParseResult_messages[g_parse_result]);                            \
      assert(false);                                                           \
    }                                                                          \
    break;                                                                     \
  }
#endif

#ifndef PARSER_DEBUG
#define BEGIN(line)                                                            \
  g_parse_result = parse_begin(line);                                          \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    break;                                                                     \
  }
#else
#define BEGIN(line)                                                            \
  g_parse_result = parse_begin(line);                                          \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    printf("Error starting line parse: %s\n",                                  \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                                     \
  }
#endif

#ifndef PARSER_DEBUG
#define FINISH()                                                               \
  g_parse_result = parse_finish();                                             \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    break;                                                                     \
  }
#else
#define FINISH()                                                               \
  g_parse_result = parse_finish();                                             \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    printf("Error finishing line parse: %s\n",                                 \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                                     \
  }
#endif

#define ALLOC_RESPONSE(result, struct_response, free_fn)                       \
  result->response = calloc(1, sizeof(struct_response));                       \
  if (result->response == NULL) {                                              \
    g_parse_result = PARSE_RESULT_OUT_OF_MEMORY;                               \
    break;                                                                     \
  }                                                                            \
  result->free_response = free_fn

#define STR(response, path, field_name)                                        \
  get_string(&response->path.field_name, #field_name)
#define INT(response, path, field_name)                                        \
  get_int(&response->path.field_name, #field_name)
#define INT_HEX(response, path, field_name)                                    \
  get_int_hex(&response->path.field_name, #field_name)
#define HEADER(request)                                                        \
    check_response(g_at_cmd_metadata[request->cmd].command_string)
