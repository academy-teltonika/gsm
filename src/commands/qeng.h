#pragma once

#include "command.h"

struct at_cmd_args_qeng {
  char *cell_type;
};

struct at_cmd_response_qeng {
  union {
    // Test.
    struct {
      // TODO: unimplemented.
    };
    // Write "servingcell" - LTE.
    struct {
      struct field state;
      struct field mode;
      struct field is_tdd;
      struct field mcc;
      struct field mnc;
      struct field cellid;
      struct field pcid;
      struct field earfcn;
      struct field freq_band_ind;
      struct field ul_bandwidth;
      struct field dl_bandwidth;
      struct field tac;
      struct field rsrp;
      struct field rsrq;
      struct field rssi;
      struct field sinr;
      struct field srxlev;
    };
    // TODO: WCDMA.
  };
};

void parse_at_cmd_qeng(const struct command_request *command,
                       struct command_result *result,
                       struct command_payload *payload);
char *format_args_at_cmd_qeng(const void *args, bool *autofree);

// void debug_print(struct at_cmd_response_qeng *response);
