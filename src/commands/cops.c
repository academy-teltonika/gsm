#include "commands/cops.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseCOPS *response = result->response;

  Field_free(&response->read.oper);
}

static void parse_test(const struct CommandRequest *request,
                       struct CommandResult *result,
                       struct CommandPayload *payload) {
  char *line = payload->lines.arr[0];
  const char *optional_args = strstr(payload->lines.arr[0], ",,");
  // Ugly, but allows to use break inside.
  do {
    BEGIN(payload->lines.arr[0]);
    REQUIRED(HEADER(request));
    while ((g_parse_result = check_list_end(",,")) != PARSE_RESULT_FOUND) {
      if (g_parse_result != PARSE_RESULT_NO_MATCH) {
        return;
      }
      char *list_member;
      g_parse_result = get_list_member_g(&list_member);
      if (g_parse_result != PARSE_RESULT_FOUND) {
        return;
      }
    }
    FINISH();
  } while (0);
}

enum ParseResult parse_at_cmd_cops(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdArgsCOPS *args = request->args;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    parse_test(request, result, payload);
    break;
  case CMD_EXEC_TYPE_READ:
      ALLOC_RESPONSE(result, struct AtCmdResponseCOPS, free_response);
      struct AtCmdResponseCOPS *response = result->response;

      BEGIN(payload->lines.arr[0]);
      REQUIRED(HEADER(request));
      REQUIRED(INT(response, read, mode)); 
      OPTIONAL(INT(response, read, format));
      OPTIONAL(STR(response, read, oper));
      OPTIONAL(INT(response, read, Act));
      FINISH();
      break;
  case CMD_EXEC_TYPE_WRITE:
  default:
    assert(false); // Unsupported.
  }

  CHECK_RESULT_LINE(1);
  if (g_parse_result == PARSE_RESULT_OK) {
    result->success = true;
  }

  return g_parse_result;
}
