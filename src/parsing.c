#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "parsing.h"
#include "utils/containers.h"

#define PARSING_MAX_FIELD_LEN 1024
#define STRING_TOKEN_DELIMITERS ",\"\r\n"
#define INT_TOKEN_DELIMITERS ",\r\n"

char *g_parser_state = NULL;
enum ParseResult g_parse_result;

const char *ParseResult_messages[] = {
    [PARSE_RESULT_OK] = "ok",
    [PARSE_RESULT_FOUND] = "field found",
    [PARSE_RESULT_FAILED_TO_PARSE_INT] = "failed to parse int",
    [PARSE_RESULT_END_OF_LINE] = "unexpected end of line",
    [PARSE_RESULT_FIELD_NOT_SET] = "pointer to field is NULL",
    [PARSE_RESULT_OUT_OF_MEMORY] = "out of memory",
    [PARSE_RESULT_FIELD_TOO_LONG] = "field too long",
    [PARSE_RESULT_LINE_NOT_EMPTY_AT_START_OF_PARSE] =
        "line was not empty at start of parsing - "
        "parsing of previous line was not finished",
    [PARSE_RESULT_LINE_NOT_EMPTY_AT_END_OF_PARSE] =
        "line was not empty at end of parsing - "
        "not all fields accounted for",
    [PARSE_RESULT_PARSER_READY] = "ready for parsing",
    [PARSE_RESULT_PARSER_FINISHED] = "parsing finished",
};

enum ParseResult parse_begin(char *line) {
  enum ParseResult ret = PARSE_RESULT_PARSER_READY;

#ifdef PARSER_DEBUG
  printf("Parse start line: %s\n", g_parser_state);
#endif
  if (g_parser_state != NULL) {
    ret = PARSE_RESULT_LINE_NOT_EMPTY_AT_START_OF_PARSE;
  }
  g_parser_state = line;

  return ret;
}

enum ParseResult parse_finish() {
  enum ParseResult ret = PARSE_RESULT_PARSER_FINISHED;

#ifdef PARSER_DEBUG
  printf("Parse end line: %s\n", g_parser_state);
#endif
  if (g_parser_state != NULL) {
    ret = PARSE_RESULT_LINE_NOT_EMPTY_AT_END_OF_PARSE;
  }
  g_parser_state = NULL;

  return ret;
}

// TODO: Test empty string tokens.
enum ParseResult get_string(struct field *field, const char *field_name) {
  if (field == NULL) {
    return PARSE_RESULT_FIELD_NOT_SET;
  }
  char *token_start = strtok_r(NULL, STRING_TOKEN_DELIMITERS, &g_parser_state);
#ifdef PARSER_DEBUG
  printf("Get str token  : [%s]\n", token_start);
#endif
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }
  size_t token_len = strnlen(token_start, PARSING_MAX_FIELD_LEN);
  // TODO: verify field too long.
  if (token_len == PARSING_MAX_FIELD_LEN - 1) {
    return PARSE_RESULT_FIELD_TOO_LONG;
  }
  field->value_string = calloc(token_len + 1, sizeof(char));
  if (field->value_string == NULL) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }
  // Safety: value's size is derived from token_start's length.
  strcpy(field->value_string, token_start);
  field->type = FIELD_TYPE_STRING;
  field->name = field_name;
  field->is_set = true;

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_int_base(struct field *field, const char *field_name, int base) {
  if (field == NULL) {
    return PARSE_RESULT_FIELD_NOT_SET;
  }
  char *token_start = strtok_r(NULL, INT_TOKEN_DELIMITERS, &g_parser_state);
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }
#ifdef PARSER_DEBUG
  printf("Get int token  : [%s]\n", token_start);
#endif
  char *token_end;
  field->value_int = strtol(token_start, &token_end, base);
  if (token_start == token_end) {
    return PARSE_RESULT_FAILED_TO_PARSE_INT;
  }
  field->type = FIELD_TYPE_INTEGER;
  field->name = field_name;
  field->is_set = true;

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_int(struct field *field, const char *field_name) {
  return get_int_base(field, field_name, 10);
}

enum ParseResult get_int_hex(struct field *field, const char *field_name) {
  return get_int_base(field, field_name, 16);
}

enum ParseResult skip_string() {
  char *token = strtok_r(NULL, STRING_TOKEN_DELIMITERS, &g_parser_state);
#ifdef PARSER_DEBUG
  printf("Skip str token : [%s]\n", token);
#endif
  if (token == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }

  return PARSE_RESULT_FOUND;
}

enum ParseResult skip_int() {
  char *token = strtok_r(NULL, INT_TOKEN_DELIMITERS, &g_parser_state);
#ifdef PARSER_DEBUG
  printf("Skip int token : [%s]\n", token);
#endif
  if (token == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }

  return PARSE_RESULT_FOUND;
}

size_t get_token_count(const char *str) {
  size_t token_count = 0;

  char *token_start;
  while (true) {
    token_start = strpbrk(str, ",:");
    if (token_start == NULL) {
      break;
    }
    token_count++;
  }

  return token_count;
}
