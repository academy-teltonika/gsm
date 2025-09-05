#pragma once

#include "command.h"

struct AtCmdResponseQNWINFO {
  union {
    struct {
      struct Field Act;
      struct Field oper;
      struct Field band;
      struct Field channel;
    } execute;
  };
};

enum ParseResult parse_at_cmd_qnwinfo(const struct CommandRequest *command,
                                      struct CommandResult *result,
                                      struct CommandPayload *payload);
