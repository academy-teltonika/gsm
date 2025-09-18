#include "commands/qeng.h"
#include "parsing.h"

static enum AtCmdQENGCellType
get_cell_type(struct Field* cell_type)
{
  if (strcmp(cell_type->value_string, "\"servingcell\"") == 0) {
    return AT_CMD_QENG_CELL_TYPE_SERVINGCELL;
  } else if (strcmp(cell_type->value_string, "\"neighbourcell\"") == 0) {
    return AT_CMD_QENG_CELL_TYPE_NEIGHBOURCELL;
  } else {
    assert(false);
  }
}

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseQENG* response = result->response;
  switch (response->write.type) {
    case AT_CMD_QENG_CELL_TYPE_SERVINGCELL:
      Field_free(&response->write.servingcell.lte.state);
      Field_free(&response->write.servingcell.lte.is_tdd);
      break;
    case AT_CMD_QENG_CELL_TYPE_NEIGHBOURCELL:
      ArrayGeneric_free(&response->write.neighbourcells);
      break;
  }
}

static void
AtCmdQENGNeighbourcellLTE_free(struct AtCmdQENGNeighbourcell* neighbourcell)
{
  Field_free(&neighbourcell->lte.lte_mode.common.cell_resel_priority);
  Field_free(&neighbourcell->lte.lte_mode.common.earfcn);
  Field_free(&neighbourcell->lte.lte_mode.common.pcid);
  Field_free(&neighbourcell->lte.lte_mode.common.rsrp);
  Field_free(&neighbourcell->lte.lte_mode.common.rsrq);
  Field_free(&neighbourcell->lte.lte_mode.common.rssi);
  Field_free(&neighbourcell->lte.lte_mode.common.sinr);
  Field_free(&neighbourcell->lte.lte_mode.common.srxlev);
  switch (neighbourcell->mode) {
    case AT_CMD_QENG_MODE_LTE:
      switch (neighbourcell->lte.lte_mode.type) {
        case AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTER:
          Field_free(&neighbourcell->lte.lte_mode.intra.s_intra_search);
          Field_free(&neighbourcell->lte.lte_mode.intra.s_non_intra_search);
          Field_free(&neighbourcell->lte.lte_mode.intra.thresh_serving_low);
          break;
        case AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTRA:
          Field_free(&neighbourcell->lte.lte_mode.inter.threshX_high);
          Field_free(&neighbourcell->lte.lte_mode.inter.threshX_low);
          break;
      }
      break;

    case AT_CMD_QENG_MODE_WCDMA:
      // TODO;
      assert(false);
      break;
  }
}

static void
AtCmdQENGNeighbourcellWCDMA_free(struct AtCmdQENGNeighbourcell* neighbourcell)
{
  switch (neighbourcell->mode) {
    case AT_CMD_QENG_MODE_LTE:
      Field_free(&neighbourcell->wcdma.lte_mode.cell_resel_priority);
      Field_free(&neighbourcell->wcdma.lte_mode.ecno);
      Field_free(&neighbourcell->wcdma.lte_mode.psc);
      Field_free(&neighbourcell->wcdma.lte_mode.rscp);
      Field_free(&neighbourcell->wcdma.lte_mode.srxlev);
      Field_free(&neighbourcell->wcdma.lte_mode.thresh_Xhigh);
      Field_free(&neighbourcell->wcdma.lte_mode.thresh_Xlow);
      Field_free(&neighbourcell->wcdma.lte_mode.uarfcn);
      break;

    case AT_CMD_QENG_MODE_WCDMA:
      // TODO;
      assert(false);
      break;
  }
}

static void
AtCmdQENGNeighbourcell_free(void* ptr)
{
  struct AtCmdQENGNeighbourcell* neighbourcell = ptr;
  switch (neighbourcell->type) {
    case AT_CMD_QENG_NEIGHBOURCELL_TYPE_LTE:
      AtCmdQENGNeighbourcellLTE_free(neighbourcell);
      break;
    case AT_CMD_QENG_NEIGHBOURCELL_TYPE_WCDMA:
      AtCmdQENGNeighbourcellWCDMA_free(neighbourcell);
      break;
  }
}

static enum ParseResult
parse_servingcell(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdResponseQENG* response = result->response;
  BEGIN_LINE_PARSE(payload->lines.arr[0]);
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

  return g_parse_result;
}

static enum ParseResult
parse_neighbourcell_wcdma(struct AtCmdQENGNeighbourcell* neighbourcell)
{
  // TODO: WCDMA mode support.
  neighbourcell->mode = AT_CMD_QENG_MODE_LTE;
  struct AtCmdQENGNeighbourcellWCDMA* neighbourcell_wcdma =
    &neighbourcell->wcdma;
  switch (neighbourcell->mode) {
    case AT_CMD_QENG_MODE_LTE:
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, uarfcn));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, cell_resel_priority));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, thresh_Xhigh));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, thresh_Xlow));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, psc));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, rscp));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, ecno));
      REQUIRED(INT(neighbourcell_wcdma, lte_mode, srxlev));
      break;
    case AT_CMD_QENG_MODE_WCDMA:
      // TODO
      assert(false);
      break;
  }

  return g_parse_result;
}

static enum ParseResult
parse_neighbourcell_lte(struct AtCmdQENGNeighbourcell* neighbourcell)
{
  // TODO: WCDMA mode support.
  neighbourcell->mode = AT_CMD_QENG_MODE_LTE;
  struct AtCmdQENGNeighbourcellLTE* neighbourcell_lte = &neighbourcell->lte;
  switch (neighbourcell->mode) {
    case AT_CMD_QENG_MODE_LTE:
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, earfcn));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, pcid));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, rsrq));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, rsrp));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, rssi));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, sinr));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, srxlev));
      REQUIRED(INT(neighbourcell_lte, lte_mode.common, cell_resel_priority));

      switch (neighbourcell_lte->lte_mode.type) {
        case AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTRA:
          REQUIRED(INT(neighbourcell_lte, lte_mode.intra, s_non_intra_search));
          REQUIRED(INT(neighbourcell_lte, lte_mode.intra, thresh_serving_low));
          REQUIRED(INT(neighbourcell_lte, lte_mode.intra, s_intra_search));
          break;
        case AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTER:
          REQUIRED(INT(neighbourcell_lte, lte_mode.inter, threshX_low));
          REQUIRED(INT(neighbourcell_lte, lte_mode.inter, threshX_high));
          // Extra fields - wrong datasheet?
          OPTIONAL(skip_int_g());
          OPTIONAL(skip_int_g());
          OPTIONAL(skip_int_g());
          OPTIONAL(skip_int_g());
          break;
        default:
          assert(false);
      }

      break;
    case AT_CMD_QENG_MODE_WCDMA:
      // TODO
      assert(false);
    default:
      assert(false);
  }

  return g_parse_result;
}

static enum ParseResult
determine_cell_type(struct AtCmdQENGNeighbourcell* neighbourcell,
                    const char* cell_type,
                    const char* access_technology)
{
  if (strcmp(cell_type, "neighbourcell intra") == 0) {
    neighbourcell->type = AT_CMD_QENG_NEIGHBOURCELL_TYPE_LTE;
    neighbourcell->lte.lte_mode.type = AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTRA;
  } else if (strcmp(cell_type, "neighbourcell inter") == 0) {
    neighbourcell->type = AT_CMD_QENG_NEIGHBOURCELL_TYPE_LTE;
    neighbourcell->lte.lte_mode.type = AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTER;
  } else if (strcmp(cell_type, "neighbourcell") == 0) {
    if (strcmp(access_technology, "LTE") == 0) {
      neighbourcell->type = AT_CMD_QENG_NEIGHBOURCELL_TYPE_LTE;
    } else if (strcmp(access_technology, "WCDMA") == 0) {
      neighbourcell->type = AT_CMD_QENG_NEIGHBOURCELL_TYPE_WCDMA;
    } else {
      return PARSE_RESULT_NO_MATCH;
    }
  } else {
    return PARSE_RESULT_NO_MATCH;
  }
  return PARSE_RESULT_OK;
}

static enum ParseResult
parse_neighbourcells(const struct CommandRequest* request,
                     struct CommandResult* result,
                     struct CommandPayload* payload)
{
  struct AtCmdResponseQENG* response = result->response;
  struct ArrayGeneric* neighbourcells = &response->write.neighbourcells;
  if (ArrayGeneric_reserve(neighbourcells,
                           payload->lines.len - 1,
                           sizeof(struct AtCmdQENGNeighbourcell),
                           AtCmdQENGNeighbourcell_free)) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }

  for (int i = 0; i < neighbourcells->max_len; i++) {
    char* line = ArrayCharPtr_get(&payload->lines, i);
    struct AtCmdQENGNeighbourcell* neighbourcell =
      ArrayGeneric_get(neighbourcells, i);
    BEGIN_LINE_PARSE(line);
    REQUIRED(HEADER(request));

    // TODO: Add parse function to get a string directly.
    struct Field cell_type, access_technology;
    REQUIRED(get_string_g(&cell_type, NULL));
    REQUIRED(get_string_g(&access_technology, NULL));
    REQUIRED(determine_cell_type(
      neighbourcell, cell_type.value_string, access_technology.value_string));
    Field_free(&cell_type);
    Field_free(&access_technology);
    switch (neighbourcell->type) {
      case AT_CMD_QENG_NEIGHBOURCELL_TYPE_LTE:
        OPTIONAL(parse_neighbourcell_lte(neighbourcell));
        break;
      case AT_CMD_QENG_NEIGHBOURCELL_TYPE_WCDMA:
        OPTIONAL(parse_neighbourcell_wcdma(neighbourcell));
        break;
    }
    FINISH_LINE_PARSE();
  }

  return g_parse_result;
}

enum ParseResult
parse_at_cmd_qeng(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdResponseQENG* response = NULL;
  struct AtCmdArgsQENG* args = request->args;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      assert(false);
      break;
    case CMD_EXEC_TYPE_WRITE:
      ALLOC_RESPONSE(result, response, struct AtCmdResponseQENG, free_response);
      switch (get_cell_type(&args->cell_type)) {
        case AT_CMD_QENG_CELL_TYPE_SERVINGCELL:
          response->write.type = AT_CMD_QENG_CELL_TYPE_SERVINGCELL;
          parse_servingcell(request, result, payload);
          break;
        case AT_CMD_QENG_CELL_TYPE_NEIGHBOURCELL:
          response->write.type = AT_CMD_QENG_CELL_TYPE_NEIGHBOURCELL;
          parse_neighbourcells(request, result, payload);
          break;
        default:
          assert(false);
      }
      break;

    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult
format_args_at_cmd_qeng(const struct CommandRequest* request,
                        char* buf,
                        size_t buf_len)
{
  const struct AtCmdArgsQENG* args = request->args;
  if (!Field_string_value_is_set(&args->cell_type)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written = snprintf(buf, buf_len, "%s", args->cell_type.value_string);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
