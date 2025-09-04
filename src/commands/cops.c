#include "commands/cops.h"
#include "parsing.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseCOPS *response = result->response;

  Field_free(&response->read.oper);
}

enum ParseResult parse_at_cmd_cops(const struct CommandRequest *request,
                       struct CommandResult *result,
                       struct CommandPayload *payload) {
  struct AtCmdArgsCOPS *args = request->args;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
      ALLOC_RESPONSE(result, struct AtCmdResponseCOPS, free_response);
      struct AtCmdResponseCOPS *response = result->response;

      BEGIN(payload->lines.arr[0]);
      REQUIRED(skip_string()); // +COPS
      REQUIRED(INT(response, read, mode)); 
      OPTIONAL(INT(response, read, format));
      OPTIONAL(STR(response, read, oper));
      FINISH();
      break;
  case CMD_EXEC_TYPE_WRITE:
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}
