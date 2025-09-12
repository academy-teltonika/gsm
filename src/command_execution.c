#include "command_execution.h"
#include "at_commands.h"
#include "command.h"
#include "formatting.h"
#include "libserialport.h"
#include "parse_result.h"
#include "parsing.h"
#include "utils/containers.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#define BUFSIZE 1024

// TODO: Refactor.
enum FormatResult format_at_command(char *command_buf, size_t command_buf_len,
                                    size_t *command_len,
                                    struct CommandRequest *request) {
  enum FormatResult result = FORMAT_RESULT_OK;
  const char *command_string;
  int n_written;
  char args_format_buf[BUFSIZE];

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    command_string = g_at_cmd_metadata[request->cmd].command_string;
    assert(command_string != NULL);
    n_written =
        snprintf(command_buf, command_buf_len, "%s=?", command_string);
    result = check_snprinft_result(sizeof(args_format_buf), n_written);
    if (result != FORMAT_RESULT_OK) {
      return result;
    }
    break;
  case CMD_EXEC_TYPE_READ:
    command_string = g_at_cmd_metadata[request->cmd].command_string;
    assert(command_string != NULL);
    n_written =
        snprintf(command_buf, command_buf_len, "%s?", command_string);
    result = check_snprinft_result(sizeof(args_format_buf), n_written);
    if (result != FORMAT_RESULT_OK) {
      return result;
    }
    break;
  case CMD_EXEC_TYPE_WRITE:
    command_string = g_at_cmd_metadata[request->cmd].command_string;
    assert(command_string != NULL);
    if (request->format_args != NULL) {
      result = request->format_args(request, args_format_buf,
                                    sizeof(args_format_buf));
      if (result != FORMAT_RESULT_OK) {
        return result;
      }
    }
    n_written = snprintf(command_buf, command_buf_len, "%s=%s",
                         command_string, args_format_buf);
    result = check_snprinft_result(sizeof(args_format_buf), n_written);
    if (result != FORMAT_RESULT_OK) {
      return result;
    }
    break;
  case CMD_EXEC_TYPE_EXECUTE:
    command_string = g_at_cmd_metadata[request->cmd].command_string;
    assert(command_string != NULL);
    n_written = snprintf(command_buf, command_buf_len, "%s", command_string);
    result = check_snprinft_result(sizeof(args_format_buf), n_written);
    if (result != FORMAT_RESULT_OK) {
      return result;
    }
    break;
  case CMD_EXEC_TYPE_RAW:
    // Should never be called without args formatting.
    assert(request->format_args != NULL); 
    result = request->format_args(request, command_buf, command_buf_len);
    break;
  }

  *command_len = strlen(command_buf) + 1;
  command_buf[*command_len - 1] = '\r';

  return FORMAT_RESULT_OK;
}

// TODO: Improve.
static size_t count_lines(const char *data) {
  size_t count = 0;
  while (*data) {
    if (*data == '\n') {
      count++;
    }
    data++;
  }
  return count / 2;
}

enum ParseResult CommandPayload_create(struct CommandPayload *payload,
                                       char *data) {
  size_t line_count = count_lines(data);
  assert(line_count != 0);
  struct ArrayCharPtr *lines = &payload->lines;
  if (ArrayCharPtr_reserve(&payload->lines, line_count)) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }

  char *line = strtok(data, "\r\n");
  for (int i = 0; i < lines->max_len; i++) {
    ArrayCharPtr_push(lines, line);
    line = strtok(NULL, "\r\n");
  }

  return PARSE_RESULT_OK;
}

enum ParseResult parse_command(const struct CommandRequest *command,
                               struct CommandResult *result, char *data) {
  enum ParseResult parse_result;
  struct CommandPayload payload;
  if ((parse_result = CommandPayload_create(&payload, data)) !=
      PARSE_RESULT_OK) {
    return parse_result;
  }

  if (payload.lines.len > 0) {
    parse_result = check_result(ArrayCharPtr_get(&payload.lines, 0));
    if (parse_result != PARSE_RESULT_NO_MATCH) {
      goto end;
    }
  }

  printf("Line count: %i\n***\n", payload.lines.len);
  for (int i = 0; i < payload.lines.len; i++) {
    printf("[%s]\n", payload.lines.arr[i]);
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
  printf("4\n");
  char command_buf[BUFSIZE];
  size_t command_len;
  enum FormatResult format_result = format_at_command(
      command_buf, sizeof(command_buf), &command_len, command);

  printf("5\n");
  if (format_result != FORMAT_RESULT_OK) {
    printf("Format error: %s\n", g_FormatResult_messages[format_result]);
    return 1;
  }

  printf("\n***\nSending command: %s\n***\n", command_buf);
  enum sp_return sp_return =
      sp_blocking_write(port, command_buf, command_len, 200);

  printf("6\n");
  return 0;
}

int serial_read_at_command(struct sp_port *port,
                           const struct CommandRequest *command,
                           struct CommandResult *result) {
  char buf[BUFSIZE] = {};
  printf("7\n");

  enum sp_return sp_return =
      sp_blocking_read(port, buf, sizeof(buf), command->timeout);
  buf[sizeof(buf) - 1] = '\0';

  printf("8\n");
  enum ParseResult parse_result = parse_command(command, result, buf);
  printf("***\nDone\n***\n\n");

  printf("9\n");
  return 0;
}

int serial_execute_command(struct sp_port *port, struct CommandRequest *command,
                           struct CommandResult *result) {
  printf("1\n");
  serial_send_at_command(port, command);
  printf("2\n");
  serial_read_at_command(port, command, result);
  printf("3\n");
  return 0;
};
