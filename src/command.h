#pragma once

#include <stdbool.h>
#include <stddef.h>
#include "utils/containers.h"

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
  CMD_EXEC_TYPE_EXECUTE
};

struct command_payload {
  struct array_char_ptr lines;
};

enum field_type {
  FIELD_TYPE_STRING,
  FIELD_TYPE_INTEGER,
  FIELD_TYPE_LIST,
  FIELD_TYPE_NULL,
};

struct field {
  char *name;
  enum field_type type;
  union {
    char *value_string;
    int value_int;
    struct field *value_list;
  };
};

struct command_response {
  struct field *fields;
};

struct command_result {
  bool success;
  enum at_cmd cmd;
  enum cmd_exec_type exec_type;
  void *args;
  void *response;
  void (*free_response)(void **);
};

struct command_request {
  enum at_cmd cmd;
  enum cmd_exec_type exec_type;
  void (*parse_response)(const struct command_request *, struct command_result *,
                struct command_payload *);
  void *args;
  char *(*format_args)(const void *, bool *);
  unsigned int command_variant;
};

extern const char *g_at_command_strings[_AT_CMD_COUNT];

int command_payload_reserve(struct command_payload *payload, size_t max_lines);
void command_payload_free(struct command_payload *payload);
int command_request_result_init(struct command_request *request,
                                struct command_result *result,
                                enum at_cmd command,
                                enum cmd_exec_type exec_type, void *args);
void command_result_free(struct command_result *result);
