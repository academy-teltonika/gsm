#pragma once

#include "command.h"

struct AtCmdArgsQENG {
  struct Field cell_type;
};

struct AtCmdResponseQENG {
  union {
    struct {
      // TODO: unimplemented.
    } test;
    // LTE.
    // TODO: WCDMA.
    struct {
      struct Field state;
      struct Field mode;
      struct Field is_tdd;
      struct Field mcc;
      struct Field mnc;
      struct Field cellid;
      struct Field pcid;
      struct Field earfcn;
      struct Field freq_band_ind;
      struct Field ul_bandwidth;
      struct Field dl_bandwidth;
      struct Field tac;
      struct Field rsrp;
      struct Field rsrq;
      struct Field rssi;
      struct Field sinr;
      struct Field srxlev;
    } write;
  };
};

enum ParseResult parse_at_cmd_qeng(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
enum FormatResult format_args_at_cmd_qeng(const struct CommandRequest *request, char *buf,
                                          size_t buf_len);

// void debug_print(struct at_cmd_response_qeng *response);
