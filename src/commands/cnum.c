#include "commands/cnum.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseCNUM *response = result->response;
  Field_free(&response->execute.alpha);
  Field_free(&response->execute.number);
}

enum ParseResult parse_at_cmd_cnum(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseCNUM *response;
  int token_count;
  char *line = payload->lines.arr[0];

  CHECK_RESULT_LINE(0);
  if (g_parse_result != PARSE_RESULT_RESULT_NOT_FOUND) {
    goto end;
  }

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    BEGIN(line);
    REQUIRED(HEADER(request));

    ALLOC_RESPONSE(result, struct AtCmdResponseCNUM, free_response);
    response = result->response;
    token_count = get_token_count(line);
    if (token_count == 4) {
      REQUIRED(STR(response, execute, alpha));
    }
    REQUIRED(STR(response, execute, number));
    REQUIRED(INT(response, execute, type));

    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }

  CHECK_RESULT_LINE(1)

end:
  if (g_parse_result == PARSE_RESULT_OK) {
    result->success = true;
  }
  return g_parse_result;
}
