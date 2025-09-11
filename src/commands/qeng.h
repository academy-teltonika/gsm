#pragma once

#include "command.h"
#include "utils/containers.h"

struct AtCmdArgsQENG {
  struct Field cell_type;
};

enum AtCmdQENGMode {
  AT_CMD_QENG_MODE_LTE,
  AT_CMD_QENG_MODE_WCDMA,
};

enum AtCmdQENGCellType {
  AT_CMD_QENG_CELL_TYPE_SERVINGCELL,
  AT_CMD_QENG_CELL_TYPE_NEIGHBOURCELLS,
};

struct AtCmdQENGServingcell {
  enum AtCmdQENGMode mode;
  union {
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
    } lte;
    struct {
      // TODO
    } wcdma;
  };
};

enum AtCmdQENGNeighbourcellLTEType {
  AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTRA,
  AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_INTER,
  AT_CMD_QENG_NEIGHBOURCELL_LTE_TYPE_WCDMA,
};

struct AtCmdQENGNeighbourcellLTE {
  enum AtCmdQENGNeighbourcellLTEType type;
  union {
    struct {
      struct Field earfcn, pcid, rsrq, rsrp, rssi, sinr, srxlev, cell_resel_priority,
          s_non_intra_search, thresh_serving_low, s_intra_search;
    } intra;
    struct {
      struct Field earfcn, pcid, rsrq, rsrp, rssi, sinr, srxlev,
          cell_resel_priority, threshX_low, threshX_high;
    } inter;
    struct {
      struct Field uarfcn, cell_resel_priority, thresh_Xhigh, thresh_Xlow, psc,
          rscp, ecno, srxlev;
    } wcdma;
  };
};

struct AtCmdQENGNeighbourcellLTETest {
  enum AtCmdQENGNeighbourcellLTEType type;
  struct {
    struct Field earcfn, pcid, rsrq, rsrp, rssi, sinr, srxlev,
        cell_resel_priority;
  } common;
  union {
    struct {
      struct Field s_non_intra_search, thresh_serving_low, s_intra_search;
    } intra;
    struct {
      struct Field threshX_low, threshX_high;
    } inter;
    struct {
      struct Field uarfcn, cell_resel_priority, thresh_Xhigh, thresh_Xlow, psc,
          rscp, ecno, srxlev;
    } wcdma;
  };
};

enum AtCmdQENGNeighbourcellWCDMAType {
  AT_CMD_QENG_NEIGHBOURCELL_WCDMA_TYPE_WCDMA,
  AT_CMD_QENG_NEIGHBOURCELL_WCDMA_TYPE_LTE,
};

struct AtCmdQENGNeighbourcellWCDMA {
  enum AtCmdQENGNeighbourcellWCDMAType type;
  union {
    struct {
      // TODO
    } wcdma;
    struct {
      // TODO
    } lte;
  };
};

// Possibly it would be better if all the fields were in the same place.
struct AtCmdQENGNeighbourcell {
  enum AtCmdQENGMode mode;
  union {
    struct AtCmdQENGNeighbourcellLTE lte;
  };
};

struct AtCmdResponseQENG {
  union {
    struct {
      // TODO: unimplemented.
    } test;
    struct {
      enum AtCmdQENGCellType type;
      union {
        struct AtCmdQENGServingcell servingcell;
        struct ArrayGeneric neigbourcells;
      };
    } write;
  };
};

enum ParseResult parse_at_cmd_qeng(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload);
enum FormatResult format_args_at_cmd_qeng(const struct CommandRequest *request, char *buf,
                                          size_t buf_len);
