#pragma once

#include "command.h"
#include "utils/containers.h"

struct AtCmdArgsCOPS {
  // TODO: unimplemented.
};

struct AtCmdCOPSOperator {
  struct Field stat;
  struct Field oper_long;
  struct Field oper_short;
  struct Field oper_numeric;
  struct Field Act;
};

struct AtCmdResponseCOPS {
  union {
    struct {
      struct ArrayGeneric operators;
      struct Field supported_modes;
      struct Field supported_formats;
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
