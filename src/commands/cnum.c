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
  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    BEGIN(payload->lines.arr[0]);
    OPTIONAL(HEADER(request));

    ALLOC_RESPONSE(result, struct AtCmdResponseCNUM, free_response);
    response = result->response;

    token_count = get_token_count(payload->lines.arr[0]);
    if (token_count == 4) {
      OPTIONAL(STR(response, execute, alpha));
    }
    REQUIRED(STR(response, execute, number));
    REQUIRED(INT(response, execute, type));

    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}
