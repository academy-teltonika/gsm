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

enum ParseResult parse_begin_g(char *line);
enum ParseResult parse_finish_g();

enum ParseResult check_result(const char *str);

enum ParseResult check_header(char **line, const char *header);
enum ParseResult check_header_g(const char *header);

enum ParseResult check_string(char **line, const char *str,
                              const char *delimiters);
enum ParseResult check_string_g(const char *str, const char *delimiters);

enum ParseResult skip_string(char **line);
enum ParseResult skip_string_g();

enum ParseResult skip_int(char **line);
enum ParseResult skip_int_g();

enum ParseResult check_list_end(const char *line, const char *delimiter);
enum ParseResult check_list_end_g(const char *delimiter);

enum ParseResult get_list_member(char **line, char **token);
enum ParseResult get_list_member_g(char **token);

enum ParseResult get_string(char **line, struct Field *field,
                            const char *field_name);
enum ParseResult get_string_g(struct Field *field, const char *field_name);

enum ParseResult get_int(char **line, struct Field *field,
                         const char *field_name);
enum ParseResult get_int_g(struct Field *field, const char *field_name);

enum ParseResult get_int_hex(char **line, struct Field *field,
                             const char *field_name);
enum ParseResult get_int_hex_g(struct Field *field, const char *field_name);

enum ParseResult count_list_members(const char *line,
                                    const char *list_end_delimiter,
                                    size_t *count);
enum ParseResult count_list_members_g(const char *list_end_delimiter,
                                      size_t *count);

size_t count_tokens(const char *line);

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
    break;                                                                     \
  }
#endif

#ifndef PARSER_DEBUG
#define OPTIONAL(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (g_parse_result != PARSE_RESULT_FOUND &&                                  \
      g_parse_result != PARSE_RESULT_END_OF_LINE &&                            \
      g_g_parse_result != PARSE_NOPARSE_RESULT_NO_MATCH) {                     \
    break;                                                                     \
  }
#else
#define OPTIONAL(parse_fn)                                                     \
  g_parse_result = parse_fn;                                                   \
  if (g_parse_result != PARSE_RESULT_FOUND &&                                  \
      g_parse_result != PARSE_RESULT_END_OF_LINE &&                            \
      g_parse_result != PARSE_RESULT_NO_MATCH) {                               \
    printf("Error while parsing OPTIONAL field: %s\n",                         \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                             \
    break;                                                                     \
  }
#endif

#ifndef PARSER_DEBUG
#define BEGIN_LINE_PARSE(line)                                                 \
  do {                                                                         \
    g_parse_result = parse_begin_g(line);                                      \
    if (g_parse_result != PARSE_RESULT_OK) {                                   \
      break;                                                                   \
    }
#else
#define BEGIN_LINE_PARSE(line)                                                 \
  do {                                                                         \
    g_parse_result = parse_begin_g(line);                                      \
    if (g_parse_result != PARSE_RESULT_OK) {                                   \
      printf("Error starting line parse: %s\n",                                \
             ParseResult_messages[g_parse_result]);                            \
      assert(false);                                                           \
    }
#endif

#ifndef PARSER_DEBUG
#define FINISH_LINE_PARSE()                                                    \
  g_parse_result = parse_finish_g();                                           \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    break;                                                                     \
  }                                                                            \
  }                                                                            \
  while (0)
#else
#define FINISH_LINE_PARSE()                                                    \
  g_parse_result = parse_finish_g();                                           \
  if (g_parse_result != PARSE_RESULT_OK) {                                     \
    printf("Error finishing line parse: %s\n",                                 \
           ParseResult_messages[g_parse_result]);                              \
    assert(false);                                                             \
  }                                                                            \
  }                                                                            \
  while (0)

#endif

#define ALLOC_RESPONSE(result, response, struct_response, free_fn)             \
  result->response = calloc(1, sizeof(struct_response));                       \
  if (result->response == NULL) {                                              \
    g_parse_result = PARSE_RESULT_OUT_OF_MEMORY;                               \
    break;                                                                     \
  }                                                                            \
  result->free_response = free_fn;                                             \
  response = result->response;

#define ALLOC_RESPONSE_UNCHECKED(result, response, struct_response, free_fn)   \
  result->response = calloc(1, sizeof(struct_response));                       \
  result->free_response = free_fn;                                             \
  response = result->response;

#define CHECK_RESULT_LINE(line)                                                \
  if (payload->lines.len > line) {                                             \
    if (g_parse_result == PARSE_RESULT_OK) {                                   \
      g_parse_result = check_result(payload->lines.arr[line]);                 \
    }                                                                          \
  }

#define STR(response, path, field_name)                                        \
  get_string_g(&response->path.field_name, #field_name)
#define INT(response, path, field_name)                                        \
  get_int_g(&response->path.field_name, #field_name)
#define INT_HEX(response, path, field_name)                                    \
  get_int_hex_g(&response->path.field_name, #field_name)
#define HEADER(request)                                                        \
  check_header_g(g_at_cmd_metadata[request->cmd].command_string)

