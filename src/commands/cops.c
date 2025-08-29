#include "commands/cops.h"
#include "command.h"
#include "parsing.h"

static void free_response(struct command_result *result) {
  struct at_cmd_response_cops *response = result->response;

  field_free(&response->oper);
}

void parse_at_cmd_cops(const struct command_request *request,
                       struct command_result *result,
                       struct command_payload *payload) {
  struct at_cmd_args_cops *args = request->args;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
      ALLOC_RESPONSE(result, struct at_cmd_response_cops, free_response);
      struct at_cmd_response_cops *response = result->response;
      BEGIN(payload->lines.arr[0]);
      REQUIRED(skip_string()); // +COPS
      REQUIRED(INT(response, mode)); 
      OPTIONAL(INT(response, format));
      OPTIONAL(STR(response, oper));
      FINISH();
      break;
  case CMD_EXEC_TYPE_WRITE:
  default:
    assert(false); // Unsupported.
  }
}
