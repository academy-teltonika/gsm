#pragma once

#include "utils/containers.h"
#include "parse_result.h"
#include "formatting.h"

enum AtCmd {
  // General
  AT_CMD_AT,
  AT_CMD_ATI,
  AT_CMD_ATE,

  // SIM
  AT_CMD_ATpQSIMSTAT,
  AT_CMD_ATpQINISTAT,

  // Network
  AT_CMD_ATpCOPS,
  AT_CMD_ATpQNWINFO,
  AT_CMD_ATpQENG,
  
  // Phonebook
  AT_CMD_ATpCNUM,
  AT_CMD_ATpCPBS,
  AT_CMD_ATpCPBR,
  AT_CMD_ATpCPBW,

  // SMS
  AT_CMD_ATpCSMS,
  AT_CMD_ATpCMGF,
  AT_CMD_ATpCMGS,

  // Packet
  AT_CMD_ATpCGDCONT,

  _AT_CMD_COUNT,
};

enum CmdExecType {
  CMD_EXEC_TYPE_TEST,
  CMD_EXEC_TYPE_READ,
  CMD_EXEC_TYPE_WRITE,
  CMD_EXEC_TYPE_EXECUTE,
  CMD_EXEC_TYPE_RAW,
};

struct CommandPayload {
  struct ArrayCharPtr lines;
};

enum FieldType {
  FIELD_TYPE_NULL,
  FIELD_TYPE_INTEGER,
  FIELD_TYPE_STRING,
  FIELD_TYPE_LIST,
};

struct Field {
  const char *name;
  enum FieldType type;
  bool is_set;
  union {
    char *value_string;
    int value_int;
  };
};

struct CommandResult {
  bool success;
  enum AtCmd cmd;
  enum CmdExecType exec_type;
  void *args;
  void *response;
  void (*free_response)(struct CommandResult *);
};

struct CommandRequest {
  enum AtCmd cmd;
  enum CmdExecType exec_type;
  enum ParseResult (*parse_response)(const struct CommandRequest *,
                                     struct CommandResult *,
                                     struct CommandPayload *);
  void *args;
  enum FormatResult (*format_args)(const struct CommandRequest *, char *,
                                   size_t);
  unsigned int command_variant;
  size_t timeout;
};

int CommandPayload_reserve(struct CommandPayload *payload, size_t max_lines);
void CommandPayload_free(struct CommandPayload *payload);
int command_init(struct CommandRequest *request, struct CommandResult *result,
                 enum AtCmd command, enum CmdExecType exec_type, void *args);
void CommandResult_free(struct CommandResult *result);

void Field_free(struct Field *field);
void Field_string_set(struct Field *field, char *value, const char *name);
void Field_integer_set(struct Field *field, int value, const char *name);
bool Field_string_is_set(const struct Field *field);
bool Field_integer_is_set(const struct Field *field);
bool Field_list_is_set(const struct Field *field);

#define ARGS_SET_STRING(args, field, value)                                    \
  Field_string_set(&args.field, value, #field);

#define ARGS_SET_INTEGER(args, field, value)                                   \
  Field_integer_set(&args.field, value, #field);
