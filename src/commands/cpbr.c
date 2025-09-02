#include "commands/cpbr.h"
#include "command.h"
#include "parsing.h"
#include <assert.h>

static void free_response(struct command_result *result) {
  struct at_cmd_response_qnwinfo *response = result->response;
}

void parse_at_cmd_cpbr(const struct command_request *command,
                          struct command_result *result,
                          struct command_payload *payload) {
  struct at_cmd_response_qnwinfo *response;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    ALLOC_RESPONSE(result, struct at_cmd_response_cpbr, free_response)
    response = result->response;

    
    BEGIN(payload->lines.arr[0]);
    
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }
}

char *format_args_at_cmd_cpbr(const void *args, bool *autofree) {
  const struct at_cmd_args_cpbr *cmd_args = args;
  if (field_string_is_set(&cmd_args->index1)) {
    assert(false);
  }
  return cmd_args->index1.value_string;
}
