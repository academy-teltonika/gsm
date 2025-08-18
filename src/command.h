#pragma once

#include <stdbool.h>

enum at_command_type {
  CMD_AT,
  CMD_ATI,
  CMD_ATE,
  CMD_ATpCNUM,
  CMD_ATpCOPS,
  CMD_ATpQNWINFO,
  CMD_ATpQSIMSTAT,
  CMD_ATpQINISTAT,
  CMD_ATpQENG,
  CMD_ATpCGDCONT,
  _CMD_COUNT,
};

enum at_cmd_exec_type { AT_CMD_TEST, AT_CMD_READ, AT_CMD_WRITE, AT_CMD_EXEC };

struct at_command {
  enum at_command_type command_type;
  enum at_cmd_exec_type exec_type;
};

enum at_cmd_parameter_type {
  END,
  STRING,
  NUMERIC,
  LIST,
};

struct at_cmd_parameter {
  char *name;
  enum at_cmd_parameter_type type;
  bool is_optional;
  struct at_cmd_parameter *param_table;
};

struct at_cmd_parameter_value {
  const struct at_cmd_parameter *parameter_type;
  union {
    int numeric_val;
    char *string_val;
    struct at_cmd_parameter_value *list_val;
  };
};

extern const char *at_command_strings[_CMD_COUNT];
extern const struct at_cmd_parameter **at_cmd_table[_CMD_COUNT];
