#pragma once

#include "command.h"

struct AtCmdResponseCMGF {
  union {
    struct {
      struct Field supported_modes;
    } test;

    struct {
      struct Field mode;
    } read;
  };
};

struct AtCmdArgsCMGF {
  struct Field mode;
};

enum ParseResult parse_at_cmd_cmgf(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
enum FormatResult format_args_at_cmd_cmgf(const struct CommandRequest *request, char *buf,
                                          size_t buf_len);
