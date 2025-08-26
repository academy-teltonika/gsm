#include "commands/qeng.h"
#include "command.h"
#include "parsing.h"
#include <assert.h>

void parse_at_cmd_qeng(const struct command *command,
                       struct command_result *result,
                       struct command_payload *payload) {
  struct at_cmd_qeng_response *response = result->response;

  switch (command->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_WRITE:
      // get_string(&response->state);
      break;
    default:
    assert(false); // Unsupported.
  }
}

char *format_args_at_cmd_qeng(const void *args, bool *autofree) {
  const struct at_cmd_qeng_args *cmd_args = args;
  return cmd_args->cell_type;
}
