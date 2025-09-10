#include "parsing.h"
#include "command.h"
#include "parse_result.h"
#include <stddef.h>
#include <string.h>

#define PARSING_MAX_FIELD_LEN 1024
#define STRING_TOKEN_DELIMITERS ",\"\r\n"
#define INT_TOKEN_DELIMITERS ",\r\n"
#define HEADER_TOKEN_DELIMITERS ": \r\n"
#define TOKEN_COUNTING_DELIMITERS ":,\r\n"

char *g_parser_state = NULL;
enum ParseResult g_parse_result;

const char *ParseResult_messages[] = {
    [PARSE_RESULT_OK] = "ok",
    [PARSE_RESULT_FOUND] = "field found",
    [PARSE_RESULT_FOUND_ERR] = "result was error",
    [PARSE_RESULT_RESULT_NOT_FOUND] = "result value was not found",
    [PARSE_RESULT_FAILED_TO_PARSE_INT] = "failed to parse int",
    [PARSE_RESULT_END_OF_LINE] = "unexpected end of line",
    [PARSE_RESULT_VALUE_NOT_SET] = "parsing function's argument is NULL",
    [PARSE_RESULT_OUT_OF_MEMORY] = "out of memory",
    [PARSE_RESULT_FIELD_TOO_LONG] = "field too long",
    [PARSE_RESULT_TOO_MANY_LINES] = "too many lines to parse",
    [PARSE_RESULT_LINE_NOT_EMPTY_AT_START_OF_PARSE] =
        "line was not empty at start of parsing - "
        "parsing of previous line was not finished",
    [PARSE_RESULT_LINE_NOT_EMPTY_AT_END_OF_PARSE] =
        "line was not empty at end of parsing - "
        "not all fields accounted for",
    [PARSE_RESULT_NO_MATCH] = "received string does not match expected string",
};

enum ParseResult parse_begin_g(char *line) {
  enum ParseResult ret = PARSE_RESULT_OK;

#ifdef PARSER_DEBUG
  printf("Parse start line: [%s]\n", g_parser_state);
#endif
  if (g_parser_state != NULL) {
    ret = PARSE_RESULT_LINE_NOT_EMPTY_AT_START_OF_PARSE;
  }
  g_parser_state = line;

  return ret;
}

enum ParseResult parse_finish_g() {
  enum ParseResult ret = PARSE_RESULT_OK;

#ifdef PARSER_DEBUG
  printf("Parse end line: [%s]\n", g_parser_state);
#endif
  if (g_parser_state != NULL) {
    ret = PARSE_RESULT_LINE_NOT_EMPTY_AT_END_OF_PARSE;
  }
  g_parser_state = NULL;

  return ret;
}

enum ParseResult get_list_member(char **line, char **member_token) {
  if (member_token == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  char *list_member_opening = strchr(*line, '(');
  if (list_member_opening == NULL) {
    return PARSE_RESULT_MALFORMED_LIST;
  }
  *line = list_member_opening;
  *member_token = strtok_r(NULL, "()", line);
  if (*member_token == NULL) {
    return PARSE_RESULT_MALFORMED_LIST;  
  }
#ifdef PARSER_DEBUG
  printf("Get list member token: [%s]\n", *member_token);
#endif

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_list_member_g(char **member_token) {
  return get_list_member(&g_parser_state, member_token);
}

enum ParseResult check_list_end(const char *line, const char *delimiter) {
  if (delimiter == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  if (g_parser_state == NULL) {
    return PARSE_RESULT_FOUND;
  }
  bool found = strncmp(line, delimiter, strlen(delimiter)) == 0;
  if (found) {
    return PARSE_RESULT_FOUND;
  } else {
    return PARSE_RESULT_NO_MATCH;
  }
}

enum ParseResult check_list_end_g(const char *delimiter) {
  return check_list_end(g_parser_state, delimiter);
}

enum ParseResult check_string(char **line, const char *str, const char *delimiters) {
  if (str == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  char *token_start = strtok_r(NULL, delimiters, line);
#ifdef PARSER_DEBUG
  printf(
      "Check string token: [%s] (len=%i) |> Comparing against: [%s] (len=%i)\n",
      token_start, strlen(token_start), str, strlen(str));
#endif
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }
  if (strncmp(str, token_start, PARSING_MAX_FIELD_LEN) != 0) {
    return PARSE_RESULT_NO_MATCH;
  };

  return PARSE_RESULT_FOUND;
}

enum ParseResult check_string_g(const char *str, const char *delimiters) {
  return check_string(&g_parser_state, str, delimiters);
}

enum ParseResult check_result(const char *line) {
#ifdef PARSER_DEBUG
  printf("Check result str: [%s] (len=%i)\n",
         line, strlen(line));
#endif
  if (line == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  if (strncmp(line, "OK", PARSING_MAX_FIELD_LEN) == 0) {
    return PARSE_RESULT_OK;
  } else if (strncmp(line, "ERROR", PARSING_MAX_FIELD_LEN) == 0) {
    return PARSE_RESULT_FOUND_ERR;
  } else {
    return PARSE_RESULT_RESULT_NOT_FOUND;
  }
}

enum ParseResult check_header(char **line, const char *header) {
  if (header == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  // TODO: Less hacky way to ignore AT prefix of commands.
  header += 2;
  char *token_start = strtok_r(NULL, HEADER_TOKEN_DELIMITERS, &g_parser_state);
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }

#ifdef PARSER_DEBUG
    printf("Check header token: [%s] (len=%i) |> Comparing against: [%s] "
           "(len=%i)\n",
           token_start, strlen(token_start), header, strlen(header));
#endif
    if (strncmp(header, token_start, PARSING_MAX_FIELD_LEN) != 0) {
      return PARSE_RESULT_NO_MATCH;
    };
    g_parser_state = g_parser_state + 1;
    return PARSE_RESULT_FOUND;
}

enum ParseResult check_header_g(const char *header) {
  return check_header(&g_parser_state, header);
}

// TODO: Test empty string tokens.
enum ParseResult get_string(char **line, struct Field *field,
                            const char *field_name) {
  if (field == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  char *token_start = strtok_r(NULL, STRING_TOKEN_DELIMITERS, line);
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
  char *value_string = calloc(token_len + 1, sizeof(char));
  if (value_string == NULL) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }
  // Safety: value's size is derived from token_start's length.
  strcpy(value_string, token_start);
  Field_string_set(field, value_string, field_name);

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_string_g(struct Field *field, const char *field_name) {
  return get_string(&g_parser_state, field, field_name);
}

enum ParseResult get_int_base(char **line, struct Field *field,
                              const char *field_name, int base) {
  if (field == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  char *token_start = strtok_r(NULL, INT_TOKEN_DELIMITERS, line);
  if (token_start == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }
#ifdef PARSER_DEBUG
  printf("Get int token  : [%s]\n", token_start);
#endif
  char *token_end;
  int value_int = strtol(token_start, &token_end, base);
  if (token_start == token_end) {
    return PARSE_RESULT_FAILED_TO_PARSE_INT;
  }
  Field_integer_set(field, value_int, field_name);

  return PARSE_RESULT_FOUND;
}

enum ParseResult get_int_base_g(struct Field *field, const char *field_name, int base) {
  return get_int_base(&g_parser_state, field, field_name, base);
}

enum ParseResult get_int_g(struct Field *value, const char *field_name) {
  return get_int_base_g(value, field_name, 10);
}

enum ParseResult get_int_hex_g(struct Field *value, const char *field_name) {
  return get_int_base_g(value, field_name, 16);
}

enum ParseResult get_int(char **line, struct Field *value, const char *field_name) {
  return get_int_base(line, value, field_name, 10);
}

enum ParseResult get_int_hex(char **line, struct Field *value, const char *field_name) {
  return get_int_base(line, value, field_name, 16);
}

enum ParseResult skip_string(char **line) {
  char *token = strtok_r(NULL, STRING_TOKEN_DELIMITERS, line);
#ifdef PARSER_DEBUG
  printf("Skip str token : [%s]\n", token);
#endif
  if (token == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }

  return PARSE_RESULT_FOUND;
}

enum ParseResult skip_string_g() {
  return skip_string(&g_parser_state);
}

enum ParseResult skip_int(char **line) {
  char *token = strtok_r(NULL, INT_TOKEN_DELIMITERS, line);
#ifdef PARSER_DEBUG
  printf("Skip int token : [%s]\n", token);
#endif
  if (token == NULL) {
    return PARSE_RESULT_END_OF_LINE;
  }

  return PARSE_RESULT_FOUND;
}

enum ParseResult skip_int_g(char **line) {
  return skip_int(&g_parser_state);
}

enum ParseResult count_list_members(const char *line,
                                    const char *list_end_delimiter,
                                    size_t *count) {
  if (line == NULL) {
    return PARSE_RESULT_VALUE_NOT_SET;
  }
  const char *list_end = NULL;
  if (list_end_delimiter != NULL) {
    list_end = strstr(line, list_end_delimiter);
    if (list_end == NULL) {
      return PARSE_RESULT_UNTERMINATED_LIST;
    }
  } else {
    list_end = line + strlen(line);
  }

  *count = 0;
  bool list_member_opened = false;
  for (int i = 0; (line + i) != list_end; i++) {
    const char c = line[i];
    switch (c) {
      case '(':
        if (!list_member_opened) {
          list_member_opened = true;
        } else {
          return PARSE_RESULT_MALFORMED_LIST;
        }
        break;
      case ')':
        if (list_member_opened) {
          list_member_opened = false;
          (*count)++;
        } else {
          return PARSE_RESULT_MALFORMED_LIST;
        }
        break;
    }
  }

#ifdef PARSER_DEBUG
  printf("Count list members: [%u]\n", *count);
#endif

  return PARSE_RESULT_FOUND;
}

enum ParseResult count_list_members_g(const char *list_end_delimiter,
                                      size_t *count) {
  return (count_list_members(g_parser_state, list_end_delimiter, count));
}

  size_t count_tokens(const char *line) {
    size_t token_count = 0;

    char *token_start;
    while (true) {
      token_start = strpbrk(line, TOKEN_COUNTING_DELIMITERS);
      if (token_start == NULL) {
        break;
      }
      token_count++;
    }
#ifdef PARSER_DEBUG
  printf("Token count : [%i]\n", token_count);
#endif

  return token_count;
}
