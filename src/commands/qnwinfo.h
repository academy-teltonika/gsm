#pragma once

#include "command.h"

struct at_cmd_response_qnwinfo {
  // Execute.
  char *Act;
  char *oper;
  char *band;
  int channel;
};

void parse_at_cmd_qnwinfo(const struct command_request *command,
                          struct command_result *result,
                          struct command_payload *payload);
