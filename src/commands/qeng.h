#include "command.h"

struct at_cmd_qeng_args {
  char *cell_type;
};

struct at_cmd_qeng_response {
  union {
    // Test.
    struct {
      size_t celltypes_count;
      // char **celltypes;
    };
    // Write "servingcell" - LTE.
    struct {
      char *state;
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
    // TODO: WCD0MA.
  };
};

void parse_at_cmd_qeng(const struct command *command,
                       struct command_result *result,
                       struct command_payload *payload);

char *format_args_at_cmd_qeng(const void *args, bool *autofree);
