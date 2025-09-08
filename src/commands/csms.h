#pragma once

#include "command.h"

struct AtCmdResponseCSMS {
  union {
    struct {
      struct Field supported_services;
    } test;

    struct {
      struct Field service;
      struct Field mt;
      struct Field mo;
      struct Field bm;
    } read;

    struct {
      struct Field mt;
      struct Field mo;
      struct Field bm;
    } write;
  };
};

struct AtCmdArgsCSMS {
  struct Field service;
};

enum ParseResult parse_at_cmd_csms(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
enum FormatResult format_args_at_cmd_csms(const struct CommandRequest *request, char *buf,
                                          size_t buf_len);
