#pragma once

#include "command.h"

struct AtCmdResponseCNUM {
  struct {
    struct Field alpha;
    struct Field number;
    struct Field type;
  } execute;
};

enum ParseResult parse_at_cmd_cnum(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
