#pragma once

#include "command.h"

struct AtCmdResponseQSIMSTAT {
  union {
    struct {
      struct Field enable;
      struct Field insertedstatus;
    } read;
  };
};

enum ParseResult parse_at_cmd_qsimstat(const struct CommandRequest *command,
                                       struct CommandResult *result,
                                       struct CommandPayload *payload);
