#pragma once

#include "command.h"

struct AtCmdResponseQINISTAT {
  union {
    struct {
      struct Field status;
    } execute;
  };
};

enum ParseResult parse_at_cmd_qinistat(const struct CommandRequest *command,
                                       struct CommandResult *result,
                                       struct CommandPayload *payload);
