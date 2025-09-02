#pragma once

#include "command.h"

struct at_cmd_response_cpbs {
  union {
    // Test
    // TODO
    
    // Read
    struct {
      struct field storage;
      struct field used;
      struct field total;
    };

    // Write
    // No response
  };
};

struct at_cmd_args_cpbs {
  struct field storage;
};

void parse_at_cmd_cpbs(const struct command_request *command,
                          struct command_result *result,
                          struct command_payload *payload);

char *format_args_at_cmd_cpbs(const void *args, bool *autofree);
