#include "command.h"
#include "commands/at_commands.h"
#include "commands/cpbs.h"
#include "utils/containers.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

const char *g_at_command_strings[_AT_CMD_COUNT] = {
    [AT_CMD_ATI] = "ATI",         [AT_CMD_ATpQNWINFO] = "AT+QNWINFO",
    [AT_CMD_ATpCOPS] = "AT+COPS", [AT_CMD_ATpCNUM] = "AT+CNUM",
    [AT_CMD_ATpQENG] = "AT+QENG", [AT_CMD_ATpCPBS] = "AT+CPBS",
    [AT_CMD_ATpCPBR] = "AT+CPBR",
};

int command_payload_reserve(struct command_payload *payload, size_t max_lines) {
  if (array_char_ptr_reserve(&payload->lines, max_lines)) {
    return 1;
  }
  return 0;
}

void command_payload_free(struct command_payload *payload) {
  array_char_ptr_free(&payload->lines);
}

int command_request_result_init(struct command_request *request,
                                struct command_result *result,
                                enum at_cmd command,
                                enum cmd_exec_type exec_type, void *args) {
  request->parse_response = NULL;
  request->format_args = NULL;
  result->response = NULL;
  result->free_response = NULL;

  switch (command) {
  case AT_CMD_ATpQENG:
    request->parse_response = parse_at_cmd_qeng;
    request->format_args = format_args_at_cmd_qeng;
    break;
  case AT_CMD_ATpQNWINFO:
    request->parse_response = parse_at_cmd_qnwinfo;
    break;
  case AT_CMD_ATpCPBS:
    request->parse_response = parse_at_cmd_cpbs;
    request->format_args = format_args_at_cmd_cpbs;
    break;
  case AT_CMD_ATpCPBR:
    assert(false);
    break;
  default:
    // Unimplemented.
    // return 2;
    assert(false);
  }

  request->cmd = command;
  result->cmd = command;
  request->exec_type = exec_type;
  result->exec_type = exec_type;
  request->args = args;
  result->args = args;

  return 0;
}

void command_result_free(struct command_result *result) {
  printf("%p,%p\n", result->response, result->free_response);
  if (result->response != NULL) {
    if (result->free_response != NULL) {
#ifdef PARSER_DEBUG
      printf("Freeing command response internal allocations\n");
#endif
      result->free_response(result);
    }

#ifdef PARSER_DEBUG
    printf("Freeing command response external allocation\n");
#endif
    free(result->response);
  }
}

void field_free(struct field *field) {
  if (field->type == FIELD_TYPE_STRING && field->value_string != NULL) {
    free(field->value_string);
  }
}

bool field_string_is_set(const struct field *field) {
  return field->is_set && field->type == FIELD_TYPE_STRING;
}

bool field_integer_is_set(const struct field *field) {
  return field->is_set && field->type == FIELD_TYPE_INTEGER;
}

bool field_list_is_set(const struct field *field) {
  return field->is_set && field->type == FIELD_TYPE_LIST;
}
