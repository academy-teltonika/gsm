#include "commands/qeng.h"
#include "parsing.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseQENG *response = result->response;
  Field_free(&response->write.state);
  Field_free(&response->write.is_tdd);
}

enum ParseResult parse_at_cmd_qeng(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseQENG *response;
  struct AtCmdArgsQENG *args = command->args;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    // LTE
    if (!Field_string_is_set(&args->cell_type)) {
      assert(false);
    }
    if (strcmp(args->cell_type.value_string, "\"servingcell\"") == 0) {
      ALLOC_RESPONSE(result, response, struct AtCmdResponseQENG, free_response);
      BEGIN_LINE_PARSE(payload->lines.arr[0]);
      REQUIRED(skip_string_g()); // +QENG
      REQUIRED(skip_string_g()); // "Servingcell"
      REQUIRED(STR(response, write, state));
      // TODO: Check if LTE or WCDMA;
      REQUIRED(skip_string_g()); // "LTE" or "WCDMA"
      REQUIRED(STR(response, write, is_tdd));
      REQUIRED(INT(response, write, mcc));
      REQUIRED(INT(response, write, mnc));
      REQUIRED(INT_HEX(response, write, cellid));
      REQUIRED(INT(response, write, pcid));
      REQUIRED(INT(response, write, earfcn));
      REQUIRED(INT(response, write, freq_band_ind));
      REQUIRED(INT(response, write, ul_bandwidth));
      REQUIRED(INT(response, write, dl_bandwidth));
      REQUIRED(INT(response, write, tac));
      REQUIRED(INT(response, write, rsrp));
      REQUIRED(INT(response, write, rsrq));
      REQUIRED(INT(response, write, rssi));
      REQUIRED(INT(response, write, sinr));
      REQUIRED(INT(response, write, srxlev));
      // TODO: There are extra fields returned from the modem for some reason.
      // Was I not using the correct datasheet?
      REQUIRED(skip_int_g());
      REQUIRED(skip_int_g());
      FINISH_LINE_PARSE();
    }
    break;
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult format_args_at_cmd_qeng(const struct CommandRequest *request, char *buf,
                                          size_t buf_len) {
  const struct AtCmdArgsQENG *args = request->args;
  if (!Field_string_is_set(&args->cell_type)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written =
      snprintf(buf, buf_len, "%s", args->cell_type.value_string);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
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
