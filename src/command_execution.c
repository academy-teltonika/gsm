#include "command_execution.h"
#include "formatting.h"
#include "libserialport.h"
#include "parsing.h"
#include <assert.h>

#define BUFSIZE 1024

enum FormatResult format_at_command(char *command_buf, size_t command_buf_len,
                                    size_t *command_len,
                                    struct CommandRequest *command) {
  enum FormatResult result = FORMAT_RESULT_OK;
  int n_written;
  const char *at_command_string = g_at_command_strings[command->cmd];
  assert(at_command_string != NULL);
  char args_format_buf[BUFSIZE];

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    n_written =
        snprintf(command_buf, command_buf_len, "%s=?", at_command_string);
    break;
  case CMD_EXEC_TYPE_READ:
    n_written =
        snprintf(command_buf, command_buf_len, "%s?", at_command_string);
    break;
  case CMD_EXEC_TYPE_WRITE:
    if (command->format_args != NULL) {
      result = command->format_args(command->args, args_format_buf,
                                    sizeof(args_format_buf));
      if (result != FORMAT_RESULT_OK) {
        return result;
      }
    }
    n_written = snprintf(command_buf, command_buf_len, "%s=%s",
                         at_command_string, args_format_buf);
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    n_written = snprintf(command_buf, command_buf_len, "%s", at_command_string);
    break;
  }

  result = check_snprinft_result(sizeof(args_format_buf), n_written);
  if (result != FORMAT_RESULT_OK) {
    return result;
  }

  *command_len = strlen(command_buf) + 1;
  command_buf[*command_len - 1] = '\r';

  return FORMAT_RESULT_OK;
}

size_t split_command_payload(struct CommandPayload *payload, char *data) {
  char *line = strtok(data, "\r\n");
  size_t line_count = 0;
  while (line != NULL) {
    if (payload->lines.len < payload->lines.max_len) {
      payload->lines.arr[payload->lines.len] = line;
      payload->lines.len++;
    }

    line_count++;
    line = strtok(NULL, "\r\n");
  }

  return line_count;
}

enum ParseResult parse_command(const struct CommandRequest *command,
                               struct CommandResult *result, char *data) {
  enum ParseResult parse_result = PARSE_RESULT_OK;

  struct CommandPayload payload;
  CommandPayload_reserve(&payload, BUFSIZE); // TODO: Move onto the stack?
  if (split_command_payload(&payload, data) > BUFSIZE) {
    parse_result = PARSE_RESULT_TOO_MANY_LINES;
    goto end;
  }

  printf("Line count: %i\n***\n", payload.lines.len);
  for (int i = 0; i < payload.lines.len; i++) {
    printf("%s\n", payload.lines.arr[i]);
  }
  printf("***\n");

  result->cmd = command->cmd;
  result->exec_type = command->exec_type;
  result->args = command->args;

  if (command->parse_response != NULL) {
    command->parse_response(command, result, &payload);
  }

end:
  CommandPayload_free(&payload);

  return parse_result;
}

int serial_send_at_command(struct sp_port *port,
                           struct CommandRequest *command) {
  char command_buf[1024];
  size_t command_len;
  enum FormatResult format_result = format_at_command(
      command_buf, sizeof(command_buf), &command_len, command);

  if (format_result != FORMAT_RESULT_OK) {
    printf("Format error: %s\n", g_FormatResult_messages[format_result]);
    return 1;
  }

  printf("\n***\nSending command: %s\n***\n", command_buf);
  enum sp_return sp_return =
      sp_blocking_write(port, command_buf, command_len, 1000);

  return 0;
}

int serial_read_at_command(struct sp_port *port,
                           const struct CommandRequest *command,
                           struct CommandResult *result) {
  char buf[2000] = {};

  enum sp_return sp_return = sp_blocking_read(port, buf, sizeof(buf), 1000);
  buf[sizeof(buf) - 1] = '\0';

  enum ParseResult parse_result = parse_command(command, result, buf);
  printf("***\nDone\n***\n\n");

  return 0;
}

int serial_execute_command(struct sp_port *port, struct CommandRequest *command,
                           struct CommandResult *result) {
  serial_send_at_command(port, command);
  serial_read_at_command(port, command, result);
  return 0;
};
