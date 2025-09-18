#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#ifdef PARSER_DEBUG
#include <stdio.h>
#endif

#include "at_command_metadata.h"
#include "command.h"
#include "parse_result.h"
#include "utils/debug.h"

extern const char* ParseResult_messages[];
extern enum ParseResult g_parse_result;

enum ParseResult
parse_begin_g(char* line);
enum ParseResult
parse_finish_g();

enum ParseResult
check_command_result(const char* str);

enum ParseResult
check_header(char** line, const char* header);
enum ParseResult
check_header_g(const char* header);

enum ParseResult
check_string(char** line, const char* str, const char* delimiters);
enum ParseResult
check_string_g(const char* str, const char* delimiters);

enum ParseResult
skip_string(char** line);
enum ParseResult
skip_string_g();

enum ParseResult
skip_int(char** line);
enum ParseResult
skip_int_g();

enum ParseResult
check_list_end(const char* line, const char* delimiter);
enum ParseResult
check_list_end_g(const char* delimiter);

enum ParseResult
get_list_member(char** line, char** token);
enum ParseResult
get_list_member_g(char** token);

enum ParseResult
get_string(char** line, struct Field* field, const char* field_name);
enum ParseResult
get_string_g(struct Field* field, const char* field_name);

enum ParseResult
get_int(char** line, struct Field* field, const char* field_name);
enum ParseResult
get_int_g(struct Field* field, const char* field_name);

enum ParseResult
get_int_hex(char** line, struct Field* field, const char* field_name);
enum ParseResult
get_int_hex_g(struct Field* field, const char* field_name);

enum ParseResult
count_list_members(const char* line,
                   const char* list_end_delimiter,
                   size_t* count);
enum ParseResult
count_list_members_g(const char* list_end_delimiter, size_t* count);

size_t
count_tokens(const char* line);

enum ParseResult
check_empty_token(const char* line);
enum ParseResult
check_empty_token_g();

bool
ParseResult_check_required(enum ParseResult result);

bool
ParseResult_check_optional(enum ParseResult result);

#define REQUIRED(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (!ParseResult_check_required(g_parse_result)) {                           \
    DEBUG_LOG(LOG_LEVEL_ERROR,                                                 \
              "Error while parsing REQUIRED field at line %i: %s",             \
              __LINE__,                                                        \
              ParseResult_messages[g_parse_result]);                           \
    break;                                                                     \
  }

#define OPTIONAL(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (!ParseResult_check_optional(g_parse_result)) {                           \
    DEBUG_LOG(LOG_LEVEL_ERROR,                                                 \
              "Error while parsing OPTIONAL field at line %i: %s",             \
              __LINE__,                                                        \
              ParseResult_messages[g_parse_result]);                           \
    break;                                                                     \
  }

#define BEGIN_LINE_PARSE(line)                                                 \
  do {                                                                         \
    g_parse_result = parse_begin_g(line);                                      \
    if (g_parse_result != PARSE_RESULT_OK) {                                   \
      DEBUG_LOG(LOG_LEVEL_WARNING,                                             \
                "Warning starting line parse: %s",                             \
                ParseResult_messages[g_parse_result]);                         \
    }

#define FINISH_LINE_PARSE()                                                    \
  g_parse_result = parse_finish_g();                                           \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    DEBUG_LOG(LOG_LEVEL_WARNING,                                               \
              "Warning finishing line parse: %s\n",                            \
              ParseResult_messages[g_parse_result]);                           \
  }                                                                            \
  }                                                                            \
  while (0)

#define ALLOC_RESPONSE(result, response, struct_response, free_fn)             \
  result->response = calloc(1, sizeof(struct_response));                       \
  if (result->response == NULL) {                                              \
    g_parse_result = PARSE_RESULT_OUT_OF_MEMORY;                               \
    break;                                                                     \
  }                                                                            \
  result->free_response = free_fn;                                             \
  response = result->response;

#define STR(response, path, field_name)                                        \
  get_string_g(&response->path.field_name, #field_name)
#define INT(response, path, field_name)                                        \
  get_int_g(&response->path.field_name, #field_name)
#define INT_HEX(response, path, field_name)                                    \
  get_int_hex_g(&response->path.field_name, #field_name)
#define HEADER(request)                                                        \
  check_header_g(g_at_cmd_metadata[request->cmd].command_string)
