#pragma once

#include "format_result.h"
#include "parse_result.h"
#include "utils/containers.h"

#include "at_commands.h"

enum CmdExecType
{
  CMD_EXEC_TYPE_BASIC,
  CMD_EXEC_TYPE_TEST,
  CMD_EXEC_TYPE_READ,
  CMD_EXEC_TYPE_WRITE,
  CMD_EXEC_TYPE_EXECUTE,
  CMD_EXEC_TYPE_RAW,
  _CMD_EXEC_TYPE_COUNT,
};

struct CommandPayload
{
  struct ArrayCharPtr lines;
};

enum FieldType
{
  FIELD_TYPE_NULL,
  FIELD_TYPE_INTEGER,
  FIELD_TYPE_STRING,
};

struct Field
{
  const char* name;
  enum FieldType type;
  bool is_set;
  union
  {
    char* value_string;
    int value_int;
  };
};

struct CommandResult
{
  bool success;
  enum AtCmd cmd;
  enum CmdExecType exec_type;
  void* args;
  void* response;
  void (*free_response)(struct CommandResult*);
};

struct CommandRequest
{
  enum AtCmd cmd;
  enum CmdExecType exec_type;
  enum ParseResult (*parse_response)(const struct CommandRequest*,
                                     struct CommandResult*,
                                     struct CommandPayload*);
  void* args;
  enum FormatResult (*format_args)(const struct CommandRequest*, char*, size_t);
  unsigned int command_variant;
  size_t timeout;
  bool skip_command_result_check;
};

int
CommandPayload_reserve(struct CommandPayload* payload, size_t max_lines);
void
CommandPayload_free(struct CommandPayload* payload);
int
command_init(struct CommandRequest* request,
             struct CommandResult* result,
             enum AtCmd command,
             enum CmdExecType exec_type,
             void* args);
void
CommandResult_free(struct CommandResult* result);

void
Field_free(struct Field* field);
void
Field_string_set_value(struct Field* field, char* value, const char* name);
void
Field_integer_set_value(struct Field* field, int value, const char* name);
void
Field_integer_set_empty(struct Field* field, const char* name);
bool
Field_string_value_is_set(const struct Field* field);
void
Field_string_set_empty(struct Field* field, const char* name);
bool
Field_integer_value_is_set(const struct Field* field);

#define ARGS_SET_STRING(args, field, value)                                    \
  Field_string_set_value(&args.field, value, #field);

#define ARGS_SET_INTEGER(args, field, value)                                   \
  Field_integer_set_value(&args.field, value, #field);
