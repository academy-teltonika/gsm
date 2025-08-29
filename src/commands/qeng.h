#pragma once

#include "command.h"

struct at_cmd_args_qeng {
  char *cell_type;
};

struct at_cmd_response_qeng {
  union {
    // Test.
    struct {
      size_t celltypes_count;
      // char **celltypes;
    };
    // Write "servingcell" - LTE.
    struct {
      char *state;
      char *mode;
      char *is_tdd;
      int mcc;
      int mnc;
      int cellid;
      int pcid;
      int earfcn;
      int freq_band_ind;
      int ul_bandwidth;
      int dl_bandwidth;
      int tac;
      int rsrp;
      int rsrq;
      int rssi;
      int sinr;
      int srxlev;
    };
    // TODO: WCDMA.
  };
};

void parse_at_cmd_qeng(const struct command_request *command,
                       struct command_result *result,
                       struct command_payload *payload);
char *format_args_at_cmd_qeng(const void *args, bool *autofree);

// void debug_print(struct at_cmd_response_qeng *response);
