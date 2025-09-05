#pragma once

#include "command.h"

struct AtCmdResponseCMGS {
  union {
    struct {
      struct Field mr;
    } write;
  };
};

struct AtCmdArgsCMGS {
  struct Field da;
  struct Field toda;
  struct Field message;
};

enum ParseResult parse_at_cmd_cmgs(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
enum FormatResult format_args_at_cmd_cmgs(const void *args, char *buf,
                                          size_t buf_len);
