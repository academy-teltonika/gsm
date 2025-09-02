#pragma once

#include "command.h"

struct at_cmd_response_cpbr {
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

struct at_cmd_args_cpbr {
  struct field index1;
  struct field index2; // TODO: Unimplemented.
};

void parse_at_cmd_cpbr(const struct command_request *command,
                       struct command_result *result,
                       struct command_payload *payload);
