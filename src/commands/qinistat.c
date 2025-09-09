#include "commands/qinistat.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"

enum ParseResult parse_at_cmd_qinistat(const struct CommandRequest *request,
                                       struct CommandResult *result,
                                       struct CommandPayload *payload) {
  struct AtCmdResponseQINISTAT *response;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    ALLOC_RESPONSE(result, struct AtCmdResponseQINISTAT, NULL);
    response = result->response;

    BEGIN(payload->lines.arr[0]);
    REQUIRED(HEADER(request));
    REQUIRED(INT(response, execute, status));
    FINISH();
    CHECK_RESULT_LINE(1);
    break;
  default:
    assert(false); // Unsupported.
  }

  if (g_parse_result == PARSE_RESULT_OK) {
    result->success = true;
  }

  return g_parse_result;
}
