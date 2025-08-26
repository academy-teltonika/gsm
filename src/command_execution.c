#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "command.h"
#include "command_execution.h"
#include "parsing.h"

int format_at_command(char *command_buf, size_t command_buf_len, size_t *command_len,
                      struct command *command) {

  const char *at_command_string =
      at_command_strings[command->cmd];
  // TODO: Move args formatting onto the stack.
  char *args;
  bool autofree_args = false;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    snprintf(command_buf, command_buf_len, "%s=?", at_command_string);
    break;
  case CMD_EXEC_TYPE_READ:
    snprintf(command_buf, command_buf_len, "%s?", at_command_string);
    break;
  case CMD_EXEC_TYPE_WRITE:
    if (command->args == NULL) {
      return 1;
    }
    args = command->format_args(command->args, &autofree_args);
    snprintf(command_buf, command_buf_len, "%s=%s", at_command_string, args);
    if (autofree_args) {
      free(args);
    }
    break;
  case CMD_EXEC_TYPE_EXEC:
    snprintf(command_buf, command_buf_len, "%s", at_command_string);
    break;
  }

  *command_len = strlen(command_buf) + 1;
  command_buf[*command_len - 1] = '\r';

  return 0;
}

int split_command_payload(struct command_payload *payload, char *data) {
  char *line = strtok(data, "\r\n");
  while (line != NULL) {
    if (payload->lines.len >= payload->lines.max_len) {
      printf("Too many lines");
      return 1;
    }
    printf("Line=%s\n", line);
    payload->lines.arr[payload->lines.len] = line;
    payload->lines.len++;
    line = strtok(NULL, "\r\n");
  }

  return 0;
}

int parse_command(const struct command *command, struct command_result *result, char* data) {
  struct command_payload payload;
  command_payload_reserve(&payload, 256); // TODO: Assign size based on command type.
  split_command_payload(&payload, data);

  printf("Lines=%i\n", payload.lines.len);
  for (int i = 0; i < payload.lines.len; i++) {
    printf("%s\n", payload.lines.arr[i]);
  }
  
  result->cmd = command->cmd;
  result->exec_type = command->exec_type;
  result->args = command->args;

  // command->parse_response(command, result, &payload);

  command_payload_free(&payload);

  return 0;
}

int serial_send_at_command(struct sp_port *port, struct command *command) {
  char command_buf[1024];
  size_t command_len;
  if (format_at_command(command_buf, sizeof(command_buf), &command_len,
                        command)) {
    printf("Format error\n");
    return 1;
  }

  int result = sp_blocking_write(port, command_buf, command_len, 1000);

  return 0;
}

int serial_read_at_command(struct sp_port *port, const struct command *command, struct command_result *result) {
  char buf[2000] = {};

  sp_blocking_read(port, buf, sizeof(buf), 1000);
  buf[sizeof(buf) - 1] = '\0';
  printf("Response=[%s]\n", buf);
  printf("\n***\nDone\n");

  parse_command(command, result, buf);

  return 0;
}

int serial_execute_command(struct sp_port *port, struct command *command, struct command_result *result) {
  serial_send_at_command(port, command);
  serial_read_at_command(port, command, result);
  return 0;
};
