#include "commands/cpbr.h"
#include "parsing.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseCPBR *response = result->response;
}

enum ParseResult parse_at_cmd_cpbr(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseCPBR *response;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    ALLOC_RESPONSE(result, struct AtCmdResponseCPBR, free_response);
    response = result->response;

    BEGIN(payload->lines.arr[0]);
    // TODO: Unimplemented.
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult format_args_at_cmd_cpbr(const struct CommandRequest *request, char *buf,
                                          size_t buf_len) {
  const struct AtCmdArgsCPBR *args = request->args;
  // TODO: Unimplemented.
  assert(false);
}
