#include "parsing.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define PARSING_MAX_FIELD_LEN 1024
#define STRING_TOKEN_DELIMITERS ",\"\r\n"
#define INT_TOKEN_DELIMITERS ",\r\n"

#define PARSER_DEBUG

char *g_parser_state = NULL;

const char *ParseResult_debug_messages[] = {
    [PARSE_RESULT_FOUND] = "field found",
    [PARSE_RESULT_FAILED_TO_PARSE_INT] = "failed to parse int",
    [PARSE_RESULT_END_OF_LINE] = "unexpected end of line",
    [PARSE_RESULT_VALUE_NOT_SET] = "pointer to field value not set",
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

enum ParseResult get_string(char **value) {
  if (value == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  char *token_start = strtok_r(NULL, STRING_TOKEN_DELIMITERS, &g_parser_state);
#ifdef PARSER_DEBUG
  printf("Get str token  : [%s]\n", token_start);
#endif
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }
  // TODO: Test if this is sufficient for detecting a string not
  // found (this check might be unnecessary).
  size_t token_len = strnlen(token_start, PARSING_MAX_FIELD_LEN);
  if (token_len == 0) {
    return PARSE_RESULT_FAILED_TO_PARSE_INT;
  }
  *value = calloc(token_len + 1, sizeof(char));
  if (*value == NULL) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }
  // Safety: value's size is derived from token_start's length.
  strcpy(*value, token_start);

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_int_base(int *value, int base) {
  if (value == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  char *token_start = strtok_r(NULL, INT_TOKEN_DELIMITERS, &g_parser_state);
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }
#ifdef PARSER_DEBUG
  printf("Get int token  : [%s]\n", token_start);
#endif
  char *token_end;
  *value = strtol(token_start, &token_end, base);
  if (token_start == token_end) {
    return PARSE_RESULT_FAILED_TO_PARSE_INT;
  }

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_int(int *value) {
  return get_int_base(value, 10);
}

enum ParseResult get_int_hex(int *value) {
  return get_int_base(value, 16);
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
