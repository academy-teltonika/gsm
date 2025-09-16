#include "command_execution.h"
#include "parsing.h"
#include "at_command_metadata.h"
#include "utils/debug.h"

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

static size_t count_lines(const char *data) {
  size_t count = 0;
  while (*data) {
    if (*data == '\n') {
      count++;
    }
    data++;
  }
  // If one or no delimiters were found, there still is one line of data.
  // Each response is typically delimited by 2 \r\n pairs.
  return count / 2 + count % 2;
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
    parse_result = check_command_result(ArrayCharPtr_get(&payload.lines, 0));
    if (parse_result != PARSE_RESULT_NO_MATCH) {
      goto end;
    }
  }

  DEBUG_LOG(0, "Line count: %i\n***", payload.lines.len);
  for (int i = 0; i < payload.lines.len; i++) {
    DEBUG_LOG(0, "[%s]", payload.lines.arr[i]);
  }
  DEBUG_LOG(0, "***");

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

struct ExecutionResult serial_send_at_command(struct sp_port *port,
                           struct CommandRequest *command) {
  struct ExecutionResult result = {.type = EXECUTION_RESULT_OK,
                                   .context = NULL};
  char command_buf[BUFSIZE];
  size_t command_len;
  enum FormatResult format_result = format_at_command(
      command_buf, sizeof(command_buf), &command_len, command);

  if (format_result != FORMAT_RESULT_OK) {
    result.context = g_FormatResult_messages[format_result];
    result.type = EXECUTION_RESULT_ERR_FORMAT;
    return result;
  }

  DEBUG_LOG(0, "***\nSending command: %s", command_buf);
  int n_written =
      sp_blocking_write(port, command_buf, command_len, 200);
  if (n_written < 0) {
    result.type = EXECUTION_RESULT_ERR_SERIAL;
    result.context = "write error";
    return result;
  }

  return result;
}

struct ExecutionResult
serial_read_at_command(struct sp_port *port,
                       const struct CommandRequest *command_request,
                       struct CommandResult *command_result) {
  struct ExecutionResult execution_result = {.type = EXECUTION_RESULT_OK,
                                             .context = NULL};
  char buf[BUFSIZE] = {};

  int num_read =
      sp_blocking_read(port, buf, sizeof(buf), command_request->timeout);
  if (num_read < 0) {
    execution_result.type = EXECUTION_RESULT_ERR_SERIAL;
    execution_result.context = "read error";
    return execution_result;
  } else if (num_read == 0) {
    execution_result.type = EXECUTION_RESULT_ERR_DATA;
    execution_result.context = "received no data from modem";
    return execution_result;
  }
  buf[sizeof(buf) - 1] = '\0';

  enum ParseResult parse_result = parse_command(command_request, command_result, buf);
  if (parse_result != PARSE_RESULT_OK) {
    execution_result.type = EXECUTION_RESULT_ERR_PARSE;
    execution_result.context = ParseResult_messages[parse_result];
    return execution_result;
  }
  DEBUG_LOG(0, "Done\n***\n\n\n");

  return execution_result;
}

struct ExecutionResult serial_execute_command(struct sp_port *port,
                                              struct CommandRequest *command,
                                              struct CommandResult *result) {
  struct ExecutionResult execution_result;
  execution_result = serial_send_at_command(port, command);
  if (execution_result.type != EXECUTION_RESULT_OK) {
    return execution_result;
  }
  execution_result = serial_read_at_command(port, command, result);
  return execution_result;
};
