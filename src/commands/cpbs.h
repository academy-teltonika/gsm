#pragma once

#include "command.h"

struct AtCmdResponseCPBS {
  union {
    struct {
      // TODO: Unimplemented.
    } test;
    
    struct {
      struct Field storage;
      struct Field used;
      struct Field total;
    } read;
  };
};

struct AtCmdArgsCPBS {
  struct Field storage;
};

enum ParseResult parse_at_cmd_cpbs(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);

enum FormatResult format_args_at_cmd_cpbs(const struct CommandRequest *request, char *buf,
                                          size_t buf_len);
