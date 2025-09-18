#include "command.h"
#include "at_command_metadata.h"
#include "utils/debug.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int
CommandPayload_reserve(struct CommandPayload* payload, size_t max_lines)
{
  if (ArrayCharPtr_reserve(&payload->lines, max_lines)) {
    return 1;
  }
  return 0;
}

void
CommandPayload_free(struct CommandPayload* payload)
{
  ArrayCharPtr_free(&payload->lines);
}

int
command_init(struct CommandRequest* request,
             struct CommandResult* result,
             enum AtCmd command,
             enum CmdExecType exec_type,
             void* args)
{
  request->parse_response = NULL;
  request->format_args = NULL;
  request->skip_command_result_check = false;
  result->response = NULL;
  result->free_response = NULL;
  result->success = false;

  struct AtCmdMetadata metadata = g_at_cmd_metadata[command];
  assert(metadata.timeout > 0);
  request->timeout = metadata.timeout;
  request->format_args = metadata.format_args;
  request->parse_response = metadata.parse_response;

  assert(command >= 0 && command < _AT_CMD_COUNT);
  request->cmd = command;
  result->cmd = command;
  assert(exec_type >= 0 && exec_type < _CMD_EXEC_TYPE_COUNT);
  request->exec_type = exec_type;
  result->exec_type = exec_type;
  request->args = args;
  result->args = args;

  return 0;
}

void
CommandResult_free(struct CommandResult* result)
{
  assert(result != NULL);
  if (result->response != NULL) {
    if (result->free_response != NULL) {
      DEBUG_LOG(LOG_LEVEL_TRACE,
                "Freeing %s response internal allocations",
                g_at_cmd_metadata[result->cmd].command_string);
      result->free_response(result);
      result->free_response = NULL;
    }

    DEBUG_LOG(LOG_LEVEL_TRACE,
              "Freeing %s response external allocation",
              g_at_cmd_metadata[result->cmd].command_string);
    free(result->response);
    result->response = NULL;
  }

  result->args = NULL;
  result->cmd = 0;
  result->exec_type = 0;
  result->success = 0;
}

void
Field_free(struct Field* field)
{
  if (field->type == FIELD_TYPE_STRING && field->value_string != NULL) {
    free(field->value_string);
  }
}

void
Field_string_set_value(struct Field* field, char* value, const char* name)
{
  field->is_set = true;
  field->type = FIELD_TYPE_STRING;
  field->name = name;
  field->value_string = value;
}

void
Field_string_set_empty(struct Field* field, const char* name)
{
  field->is_set = false;
  field->type = FIELD_TYPE_STRING;
  field->name = name;
}

void
Field_integer_set_value(struct Field* field, int value, const char* name)
{
  field->is_set = true;
  field->type = FIELD_TYPE_INTEGER;
  field->name = name;
  field->value_int = value;
}

void
Field_integer_set_empty(struct Field* field, const char* name)
{
  field->is_set = false;
  field->type = FIELD_TYPE_INTEGER;
  field->name = name;
}

bool
Field_string_value_is_set(const struct Field* field)
{
  return field->is_set && field->type == FIELD_TYPE_STRING;
}

bool
Field_integer_value_is_set(const struct Field* field)
{
  return field->is_set && field->type == FIELD_TYPE_INTEGER;
}
