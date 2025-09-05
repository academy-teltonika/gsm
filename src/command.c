#include "command.h"
#include "at_commands.h"
#include <stdio.h>
#include <stdlib.h>

#define AT_CMD_BASIC(x) [AT_CMD_##x] = #x
#define AT_CMD_EXTENDED(x) [AT_CMD_ATp##x] = "AT+" #x

const char *g_at_command_strings[_AT_CMD_COUNT] = {
    // General
    AT_CMD_BASIC(AT),
    AT_CMD_BASIC(ATI),

    // Network
    AT_CMD_EXTENDED(COPS),
    AT_CMD_EXTENDED(QNWINFO),
    AT_CMD_EXTENDED(QENG),

    // Phonebook
    AT_CMD_EXTENDED(CNUM),
    AT_CMD_EXTENDED(CPBS),
    AT_CMD_EXTENDED(CPBR),
    AT_CMD_EXTENDED(CPBW),

    // SMS
    AT_CMD_EXTENDED(CSMS),
    AT_CMD_EXTENDED(CMGF),
    AT_CMD_EXTENDED(CMGS),
};

int CommandPayload_reserve(struct CommandPayload *payload, size_t max_lines) {
  if (array_char_ptr_reserve(&payload->lines, max_lines)) {
    return 1;
  }
  return 0;
}

void CommandPayload_free(struct CommandPayload *payload) {
  array_char_ptr_free(&payload->lines);
}

int command_init(struct CommandRequest *request, struct CommandResult *result,
                 enum AtCmd command, enum CmdExecType exec_type, void *args) {
  request->parse_response = NULL;
  request->format_args = NULL;
  result->response = NULL;
  result->free_response = NULL;

  struct AtCmdMetadata metadata = g_at_cmd_metadata[command];
  request->format_args = metadata.format_args;
  request->parse_response = metadata.parse_response;

  request->cmd = command;
  result->cmd = command;
  request->exec_type = exec_type;
  result->exec_type = exec_type;
  request->args = args;
  result->args = args;

  return 0;
}

void CommandResult_free(struct CommandResult *result) {
  if (result->response != NULL) {
    if (result->free_response != NULL) {
#ifdef PARSER_DEBUG
      printf("Freeing %s response internal allocations\n",
             g_at_command_strings[result->cmd]);
#endif
      result->free_response(result);
    }

#ifdef PARSER_DEBUG
    printf("Freeing %s response external allocation\n",
           g_at_command_strings[result->cmd]);
#endif
    free(result->response);
  }
}

void Field_free(struct Field *field) {
  if (field->type == FIELD_TYPE_STRING && field->value_string != NULL) {
    free(field->value_string);
  }
}

void Field_string_set(struct Field *field, char *value, const char *name) {
  field->is_set = true;
  field->type = FIELD_TYPE_STRING;
  field->name = name;
  field->value_string = value;
}

void Field_integer_set(struct Field *field, int value, const char *name) {
  field->is_set = true;
  field->type = FIELD_TYPE_INTEGER;
  field->name = name;
  field->value_int = value;
}

bool Field_string_is_set(const struct Field *field) {
  return field->is_set && field->type == FIELD_TYPE_STRING;
}

bool Field_integer_is_set(const struct Field *field) {
  return field->is_set && field->type == FIELD_TYPE_INTEGER;
}

bool Field_list_is_set(const struct Field *field) {
  return field->is_set && field->type == FIELD_TYPE_LIST;
}
