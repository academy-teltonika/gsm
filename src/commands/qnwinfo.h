#pragma once

#include "command.h"

struct at_cmd_response_qnwinfo {
  union {
    // Execute.
    struct {
      struct field Act;
      struct field oper;
      struct field band;
      struct field channel;
    };
  };
};

void parse_at_cmd_qnwinfo(const struct command_request *command,
                          struct command_result *result,
                          struct command_payload *payload);
