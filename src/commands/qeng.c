#include "commands/qeng.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"
#include "utils/containers.h"
#include <assert.h>
#include <string.h>

static bool is_servingcell(struct Field *cell_type) {
  return strcmp(cell_type->value_string, "\"servingcell\"") == 0;
}

static bool is_neighbourcell(struct Field *cell_type) {
  return strcmp(cell_type->value_string, "\"neighbourcell\"") == 0;
}

static void free_response(struct CommandResult *result) {
  struct AtCmdArgsQENG *args = result->args;
  struct AtCmdResponseQENG *response = result->response;
  switch (result->exec_type) {
  case CMD_EXEC_TYPE_WRITE:
    // TODO: Use enum AtCmdQENGMode for this:
    if (!Field_string_is_set(&args->cell_type)) {
      assert(false);
    }
    if (is_servingcell(&args->cell_type)) {
      Field_free(&response->write.servingcell.lte.state);
      Field_free(&response->write.servingcell.lte.is_tdd);
    } else if (is_neighbourcell(&args->cell_type)) {
      ArrayGeneric_free(&response->write.neigbourcells);
    } else {
      assert(false); // Args were bullshit.
    }
  default:
    assert(false);
  }
}

static void parse_servingcell(const struct CommandRequest *request,
                              struct CommandResult *result,
                              struct CommandPayload *payload) {
  struct AtCmdResponseQENG *response;
  BEGIN_LINE_PARSE(payload->lines.arr[0]);
  ALLOC_RESPONSE(result, response, struct AtCmdResponseQENG, free_response);
  REQUIRED(HEADER(request));
  REQUIRED(check_string_g("servingcell", "\""));
  REQUIRED(STR(response, write.servingcell.lte, state));
  // TODO: Check if LTE or WCDMA;
  REQUIRED(skip_string_g()); // "LTE" or "WCDMA"
  // LTE
  REQUIRED(STR(response, write.servingcell.lte, is_tdd));
  REQUIRED(INT(response, write.servingcell.lte, mcc));
  REQUIRED(INT(response, write.servingcell.lte, mnc));
  REQUIRED(INT_HEX(response, write.servingcell.lte, cellid));
  REQUIRED(INT(response, write.servingcell.lte, pcid));
  REQUIRED(INT(response, write.servingcell.lte, earfcn));
  REQUIRED(INT(response, write.servingcell.lte, freq_band_ind));
  REQUIRED(INT(response, write.servingcell.lte, ul_bandwidth));
  REQUIRED(INT(response, write.servingcell.lte, dl_bandwidth));
  REQUIRED(INT(response, write.servingcell.lte, tac));
  REQUIRED(INT(response, write.servingcell.lte, rsrp));
  REQUIRED(INT(response, write.servingcell.lte, rsrq));
  REQUIRED(INT(response, write.servingcell.lte, rssi));
  REQUIRED(INT(response, write.servingcell.lte, sinr));
  REQUIRED(INT(response, write.servingcell.lte, srxlev));
  // TODO: There are extra fields returned from the modem for some reason.
  // Was I not using the correct datasheet?
  REQUIRED(skip_int_g());
  REQUIRED(skip_int_g());
  FINISH_LINE_PARSE();
}

enum ParseResult
parse_neighbourcell_lte(struct AtCmdQENGNeighbourcell *neighbourcell) {
  struct AtCmdQENGNeighbourcellLTE *neighbourcell_lte = &neighbourcell->lte;
  // TODO ugly.
  do {
    // TODO Add a parse function to get a string directy.
    struct Field cell_type;
    REQUIRED(get_string_g(&cell_type, NULL));
    if (strcmp(cell_type.value_string, "\"neighbourcell intra\"")) {
      neighbourcell_lte->type = AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTRA;
      REQUIRED(INT(neighbourcell_lte, intra, earfcn));
      REQUIRED(INT(neighbourcell_lte, intra, pcid));
      REQUIRED(INT(neighbourcell_lte, intra, rsrq));
      REQUIRED(INT(neighbourcell_lte, intra, rsrp));
      REQUIRED(INT(neighbourcell_lte, intra, rssi));
      REQUIRED(INT(neighbourcell_lte, intra, sinr));
      REQUIRED(INT(neighbourcell_lte, intra, srxlev));
      REQUIRED(INT(neighbourcell_lte, intra, cell_resel_priority));
      REQUIRED(INT(neighbourcell_lte, intra, s_non_intra_search));
      REQUIRED(INT(neighbourcell_lte, intra, thresh_serving_low));
      REQUIRED(INT(neighbourcell_lte, intra, s_intra_search));
    } else if (strcmp(cell_type.value_string, "\"neighbourcell inter\"")) {
      neighbourcell_lte->type = AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTER;
      REQUIRED(INT(neighbourcell_lte, inter, earfcn));
      REQUIRED(INT(neighbourcell_lte, inter, pcid));
      REQUIRED(INT(neighbourcell_lte, inter, rsrq));
      REQUIRED(INT(neighbourcell_lte, inter, rsrp));
      REQUIRED(INT(neighbourcell_lte, inter, rssi));
      REQUIRED(INT(neighbourcell_lte, inter, sinr));
      REQUIRED(INT(neighbourcell_lte, inter, srxlev));
      REQUIRED(INT(neighbourcell_lte, inter, cell_resel_priority));
      REQUIRED(INT(neighbourcell_lte, inter, threshX_low));
    } else if (strcmp(cell_type.value_string, "\"neighbourcell\"")) {
      neighbourcell_lte->type = AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_WCDMA;
    }
  } while (0);
    return g_parse_result;
}

// TODO: Only works in LTE mode.
void parse_neighbourcell(const struct CommandRequest *request,
                         struct CommandResult *result,
                         struct CommandPayload *payload) {
  struct AtCmdResponseQENG *response;
  ALLOC_RESPONSE_UNCHECKED(result, response, struct AtCmdResponseQENG,
                           free_response);
  if (response == NULL) {
    g_parse_result = PARSE_RESULT_OUT_OF_MEMORY;
    return;
  }
  for (int i = 0; i < payload->lines.len - 1; i++) {
    char *line = ArrayCharPtr_get(&payload->lines, i);
    struct ArrayGeneric *neighbourcells = &response->write.neigbourcells;
    struct AtCmdQENGNeighbourcell *neighbourcell =
        ArrayGeneric_get(neighbourcells, i);
    BEGIN_LINE_PARSE(line);
    REQUIRED(HEADER(request));
    REQUIRED(parse_neighbourcell_lte(neighbourcell));
    FINISH_LINE_PARSE();
  }
}

enum ParseResult parse_at_cmd_qeng(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseQENG *response;
  struct AtCmdArgsQENG *args = request->args;

  CHECK_RESULT_LINE(0);
  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    // LTE
    if (!Field_string_is_set(&args->cell_type)) {
      assert(false);
    }
    if (is_servingcell(&args->cell_type)) {
      parse_servingcell(request, result, payload);
    } else if (is_neighbourcell(&args->cell_type)) {
      parse_neighbourcell(request, result, payload);
    } else {
      assert(false); // Args were bullshit.
    }
    break;
  default:
    assert(false); // Unsupported.
  }
  CHECK_RESULT_LINE(payload->lines.len - 1);

  return g_parse_result;
}

enum FormatResult format_args_at_cmd_qeng(const struct CommandRequest *request, char *buf,
                                          size_t buf_len) {
  const struct AtCmdArgsQENG *args = request->args;
  if (!Field_string_is_set(&args->cell_type)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written = snprintf(buf, buf_len, "%s", args->cell_type.value_string);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
