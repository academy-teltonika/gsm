#pragma once

#include "command.h"

struct AtCmdResponseCPBR {
  union {
    struct {
      // TODO: Unimplemented.
    } test;
    struct {
      struct Field index1;
      struct Field number;
      struct Field type;
      struct Field text;
    } write;
  };
};

struct AtCmdArgsCPBR {
  struct Field index1;
  // struct Field index2; // TODO: Unimplemented.
};

enum FormatResult format_args_at_cmd_cpbr(const struct CommandRequest *request, char *buf,
                                          size_t buf_len);
enum ParseResult parse_at_cmd_cpbr(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
