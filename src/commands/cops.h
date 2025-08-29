#pragma once

#include "command.h"
#include "utils/containers.h"

struct at_cmd_args_cops {
  // TODO: unimplemented.
};

struct at_cmd_response_cops {
  union {
    // Test.
    struct {
      // TODO: unimplemented.
    };
    // Read.
    struct {
      int mode;
      struct optional_int format;
      char *oper;
      struct optional_int Act;
    };
    // Write.
    struct {
      // TODO: unimplemented.
    };
  };
};

void parse_at_cmd_qeng(const struct command_request *command,
                       struct command_result *result,
                       struct command_payload *payload);
