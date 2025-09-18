#include "parse_result.h"

const char* ParseResult_messages[] = {
  [PARSE_RESULT_OK] = "Ok",
  [PARSE_RESULT_FOUND_ERR] = "Result was an error",
  [PARSE_RESULT_FAILED_TO_PARSE_INT] = "Failed to parse int",
  [PARSE_RESULT_FAILED_TO_PARSE_STRING] = "Failed to parse string",
  [PARSE_RESULT_END_OF_LINE] = "Unexpected end of line",
  [PARSE_RESULT_VALUE_NOT_SET] = "Larsing function's argument is NULL",
  [PARSE_RESULT_OUT_OF_MEMORY] = "Out of memory",
  [PARSE_RESULT_FIELD_TOO_LONG] = "Field too long",
  [PARSE_RESULT_NO_DATA] = "Received lines contain no valid data",
  [PARSE_RESULT_COMMAND_RESULT_NOT_FOUND] = "Command result was not found",
  [PARSE_RESULT_INCORRECT_HEADER] = "Received command header does not match expected header",
  [PARSE_RESULT_TOO_MANY_LINES] = "Too many lines to parse",
  [PARSE_RESULT_LINE_NOT_EMPTY_AT_START_OF_PARSE] =
    "Line was not empty at start of parsing - "
    "parsing of previous line was not finished",
  [PARSE_RESULT_LINE_NOT_EMPTY_AT_END_OF_PARSE] =
    "Line was not empty at end of parsing - "
    "not all fields accounted for",
  [PARSE_RESULT_NO_MATCH] = "Received string does not match expected string",
};
