#include "commands/qeng.h"
#include "parsing.h"

void parse_at_cmd_qeng(const struct command_request *command,
                       struct command_result *result,
                       struct command_payload *payload) {
  struct at_cmd_args_qeng *args = command->args;
  struct at_cmd_response_qeng *response = result->response;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    // LTE
    if (strcmp(args->cell_type, "\"servingcell\"") == 0) {
      ALLOC_RESPONSE(result, struct at_cmd_response_qeng, free_response_simple);
      BEGIN(payload->lines.arr[0]);
      REQUIRED(skip_string()); // +QENG
      REQUIRED(skip_string()); // "Servingcell"
      REQUIRED(get_string(&response->state));
      // TODO: Check if LTE or WCDMA;
      REQUIRED(skip_string()); // "LTE" or "WCDMA"
      REQUIRED(get_string(&response->is_tdd));
      REQUIRED(get_int(&response->mcc));
      REQUIRED(get_int(&response->mnc));
      REQUIRED(get_int_hex(&response->cellid));
      REQUIRED(get_int(&response->pcid));
      REQUIRED(get_int(&response->earfcn));
      REQUIRED(get_int(&response->freq_band_ind));
      REQUIRED(get_int(&response->ul_bandwidth));
      REQUIRED(get_int(&response->dl_bandwidth));
      REQUIRED(get_int(&response->tac));
      REQUIRED(get_int(&response->rsrp));
      REQUIRED(get_int(&response->rsrq));
      REQUIRED(get_int(&response->rssi));
      REQUIRED(get_int(&response->sinr));
      REQUIRED(get_int(&response->srxlev));
      // TODO: There are extra fields returned from the modem for some reason.
      // Was I not using the correct datasheet?
      REQUIRED(skip_int());
      REQUIRED(skip_int());
      FINISH();
    }
    break;
  default:
    assert(false); // Unsupported.
  }
}

char *format_args_at_cmd_qeng(const void *args, bool *autofree) {
  const struct at_cmd_args_qeng *cmd_args = args;
  return cmd_args->cell_type;
}

// void debug_print(struct at_cmd_response_qeng *response) {
//   char *state;
//   printf("state: %s\nis_tdd: %s\nmcc: %i\nmnc: %i\ncellid: %i\npcid: "
//          "%i\nearfcn: %i\nfreq_band_ind: %i\nul_bandwidth: "
//          "%i\ndl_bandwidth: %i\ntac: %i\nrsrp: %i\nrsrq: %i\n"
//          "rssi: %i\nsinr: %i\nsrxlev: %i\n",
//          response->state, response->is_tdd, response->mcc, response->mnc,
//          response->cellid, response->pcid, response->earfcn,
//          response->freq_band_ind, response->ul_bandwidth,
//          response->dl_bandwidth, response->tac, response->rsrp, response->rsrq,
//          response->rssi, response->sinr, response->srxlev);
// }
