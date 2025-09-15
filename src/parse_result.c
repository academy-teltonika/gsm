#include "parse_result.h"

const char *ParseResult_messages[] = {
    [PARSE_RESULT_OK] = "ok",
    [PARSE_RESULT_FOUND] = "field found", // TODO: Remove.
    [PARSE_RESULT_FOUND_ERR] = "result was error",
    [PARSE_RESULT_FOUND_OK] = "result value was not found",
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

