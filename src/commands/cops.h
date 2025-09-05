#pragma once

#include "command.h"

struct AtCmdArgsCOPS {
  // TODO: unimplemented.
};

struct AtCmdResponseCOPS {
  union {
    struct {
      // TODO: unimplemented.
    } test;
    // Read.
    struct {
      struct Field mode;
      struct Field format;
      struct Field oper;
      struct Field Act;
    } read;
    struct {
      // TODO: unimplemented.
    } write;
  };
};

enum ParseResult parse_at_cmd_cops(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
