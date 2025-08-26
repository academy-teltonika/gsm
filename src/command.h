#pragma once

#include <stdbool.h>
#include <stddef.h>
#include "utils/containers.h"

// enum cmd_payload_type {
//   CMD_PAYLOAD_TYPE_NO_RESPONSE,
//   CMD_PAYLOAD_TYPE_NO_HEADER,
//   CMD_PAYLOAD_TYPE_HEADER_SINGLE,
//   CMD_PAYLOAD_TYPE_HEADER_MULTIPLE,
//   CMD_PAYLOAD_TYPE_HEADER_MULTIPLE_MULTILINE
// };

enum at_cmd {
  AT_CMD_AT,
  AT_CMD_ATI,
  AT_CMD_ATE,
  AT_CMD_ATpCNUM,
  AT_CMD_ATpCOPS,
  AT_CMD_ATpQNWINFO,
  AT_CMD_ATpQSIMSTAT,
  AT_CMD_ATpQINISTAT,
  AT_CMD_ATpQENG,
  AT_CMD_ATpCGDCONT,
  _AT_CMD_COUNT,
};

enum cmd_exec_type {
  CMD_EXEC_TYPE_TEST,
  CMD_EXEC_TYPE_READ,
  CMD_EXEC_TYPE_WRITE,
  CMD_EXEC_TYPE_EXEC
};

struct command_payload {
  struct array_char_ptr lines;
};

struct command_result {
  bool success;
  enum at_cmd cmd;
  enum cmd_exec_type exec_type;
  void *args;
  void *response;
};

struct command {
  enum at_cmd cmd;
  enum cmd_exec_type exec_type;
  void (*parse_response)(const struct command *, struct command_result *,
                struct command_payload *);
  void *args;
  char *(*format_args)(const void *, bool *);
  // unsigned int command_variant;
};

extern const char *at_command_strings[_AT_CMD_COUNT];

int command_payload_reserve(struct command_payload *payload, size_t max_lines);
void command_payload_free(struct command_payload *payload);
