#include "commands/qnwinfo.h"
#include "parsing.h"

void parse_at_cmd_qnwinfo(const struct command_request *command,
                          struct command_result *result,
                          struct command_payload *payload) {
  struct at_cmd_response_qnwinfo *response = result->response;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    ALLOC_RESPONSE(result, struct at_cmd_response_qnwinfo, free_response_simple)
    BEGIN(payload->lines.arr[0]);
    REQUIRED(skip_string()); // +QNWINFO
    REQUIRED(get_string(&response->Act));
    REQUIRED(get_string(&response->oper));
    REQUIRED(get_string(&response->band));
    REQUIRED(get_int(&response->channel));
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }
}
