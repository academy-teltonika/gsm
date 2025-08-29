#include "commands/cops.h"
#include "command.h"
#include "parsing.h"

void parse_at_cmd_cops(const struct command_request *request,
                       struct command_result *result,
                       struct command_payload *payload) {
  struct at_cmd_args_cops *args = request->args;
  struct at_cmd_response_cops *response = result->response;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
      ALLOC_RESPONSE(result, struct at_cmd_response_cops, free_response_simple);
      BEGIN(payload->lines.arr[0]);
      REQUIRED(skip_string()); // +COPS
      REQUIRED(get_int(&response->mode)); 
      OPTIONAL(get_optional_int(&response->format));
      OPTIONAL(get_string(&response->oper));
      FINISH();
      break;
  case CMD_EXEC_TYPE_WRITE:
  default:
    assert(false); // Unsupported.
  }
}
