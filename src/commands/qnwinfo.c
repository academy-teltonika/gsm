#include "commands/qnwinfo.h"
#include "command.h"
#include "parsing.h"
#include <stdio.h>

static void free_response(struct command_result *result) {
  struct at_cmd_response_qnwinfo *response = result->response;
  field_free(&response->Act);
  field_free(&response->oper);
  field_free(&response->band);
}

void parse_at_cmd_qnwinfo(const struct command_request *command,
                          struct command_result *result,
                          struct command_payload *payload) {

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    ALLOC_RESPONSE(result, struct at_cmd_response_qnwinfo, free_response)
    struct at_cmd_response_qnwinfo *response = result->response;

    BEGIN(payload->lines.arr[0]);
    REQUIRED(skip_string()); // +QNWINFO
    REQUIRED(STR(response, Act));
    REQUIRED(STR(response, oper));
    REQUIRED(STR(response, band));
    REQUIRED(INT(response, channel));
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }
}
