#include "commands/cpbs.h"
#include "command.h"
#include "parsing.h"
#include <assert.h>

static void free_response(struct command_result *result) {
  struct at_cmd_response_cpbs *response = result->response;
  field_free(&response->storage);
}

void parse_at_cmd_cpbs(const struct command_request *command,
                       struct command_result *result,
                       struct command_payload *payload) {
  struct at_cmd_response_cpbs *response;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
    ALLOC_RESPONSE(result, struct at_cmd_response_cpbs, free_response)
    response = result->response;
    BEGIN(payload->lines.arr[0]);
    REQUIRED(STR(response, storage));
    REQUIRED(INT(response, used));
    REQUIRED(INT(response, total));
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }
}

char *format_args_at_cmd_cpbs(const void *args, bool *autofree) {
  const struct at_cmd_args_cpbs *cmd_args = args;
  if (field_string_is_set(&cmd_args->storage)) {
    assert(false);
  }
  return cmd_args->storage.value_string;
}
