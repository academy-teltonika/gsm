#include "command_execution.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define BUFSIZE 1024

const char* ExecutionResultType_messages[] = {
  [EXECUTION_RESULT_OK] = "Ok",
  [EXECUTION_RESULT_ERR_PARSE] = "Response parsing error",
  [EXECUTION_RESULT_ERR_FORMAT] = "Argument formatting error",
  [EXECUTION_RESULT_ERR_SERIAL] = "Serial port error",
  [EXECUTION_RESULT_ERR_DATA] = "Modem error",
};

// TODO: Refactor command formatting.
static enum FormatResult
format_at_command_basic_extended(char* command_buf,
                                 size_t command_buf_len,
                                 size_t* command_len,
                                 struct CommandRequest* request)
{
  enum FormatResult result = FORMAT_RESULT_OK;
  const char* command_string;
  int n_written;
  char args_format_buf[BUFSIZE];

  command_string = g_at_cmd_metadata[request->cmd].command_string;
  assert(command_string != NULL);

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_BASIC:
      if (request->args != NULL) {
        n_written = snprintf(command_buf,
                             command_buf_len,
                             "%s%s",
                             command_string,
                             (char*)request->args);
      } else {
        n_written =
          snprintf(command_buf, command_buf_len, "%s", command_string);
      }
      break;
    case CMD_EXEC_TYPE_TEST:
      n_written =
        snprintf(command_buf, command_buf_len, "%s=?", command_string);
      break;
    case CMD_EXEC_TYPE_READ:
      n_written = snprintf(command_buf, command_buf_len, "%s?", command_string);
      break;
    case CMD_EXEC_TYPE_WRITE:
      if (request->format_args != NULL) {
        result = request->format_args(
          request, args_format_buf, sizeof(args_format_buf));
        if (result != FORMAT_RESULT_OK) {
          return result;
        }
      }
      n_written = snprintf(
        command_buf, command_buf_len, "%s=%s", command_string, args_format_buf);
      break;
    case CMD_EXEC_TYPE_EXECUTE:
      n_written = snprintf(command_buf, command_buf_len, "%s", command_string);
      break;
    default:
      assert(false);
  }

  result = check_snprinft_result(sizeof(args_format_buf), n_written);

  return result;
}

static enum FormatResult
format_at_command_raw(char* command_buf,
                      size_t command_buf_len,
                      size_t* command_len,
                      struct CommandRequest* request)
{
  enum FormatResult result = FORMAT_RESULT_OK;
  assert(request->format_args != NULL);
  result = request->format_args(request, command_buf, command_buf_len);
  return result;
}

enum FormatResult
format_at_command(char* command_buf,
                  size_t command_buf_len,
                  size_t* command_len,
                  struct CommandRequest* request)
{
  enum FormatResult result = FORMAT_RESULT_OK;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_BASIC:
    case CMD_EXEC_TYPE_TEST:
    case CMD_EXEC_TYPE_READ:
    case CMD_EXEC_TYPE_WRITE:
    case CMD_EXEC_TYPE_EXECUTE:
      format_at_command_basic_extended(
        command_buf, command_buf_len, command_len, request);
      break;
    case CMD_EXEC_TYPE_RAW:
      format_at_command_raw(command_buf, command_buf_len, command_len, request);
      break;
    default:
      assert(false);
  }

  *command_len = strlen(command_buf) + 1;
  command_buf[*command_len - 1] = '\r';

  return result;
}

static size_t
count_lines(const char* data)
{
  assert(data != NULL);
  size_t count = 0;
  const char* last_delimiter = NULL;
  while (*data) {
    if (*data == '\n') {
      if (last_delimiter == NULL || data - last_delimiter > 2) {
        count++;
      }
      last_delimiter = data;
    }
    data++;
  }
  // We subtract 1 line because we overcount the ending delimiter.
  // There are some responses which don't have an ending delimiter, so we must
  // check if the ending delimiter exists instead of just always
  // subtracting 1.
  // "\r\n<data>\r\n<data>\r\n\0"
  // VS
  // "\r\n<data>\r\n<data>0"
  if (data - last_delimiter == 1) {
    count--;
  }
  return count;
}

enum ParseResult
CommandPayload_create(struct CommandPayload* payload, char* data)
{
  size_t line_count = count_lines(data);
  assert(line_count != 0);
  struct ArrayCharPtr* lines = &payload->lines;
  if (ArrayCharPtr_reserve(&payload->lines, line_count)) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }

  char* line = strtok(data, "\r\n");
  for (int i = 0; i < lines->max_len; i++) {
    ArrayCharPtr_push(lines, line);
    line = strtok(NULL, "\r\n");
  }

  return PARSE_RESULT_OK;
}

enum ParseResult
parse_command_response(const struct CommandRequest* request,
                       struct CommandResult* result,
                       char* data)
{
  enum ParseResult parse_result;
  struct CommandPayload payload;

  DEBUG_LOG(LOG_LEVEL_TRACE, "Raw response:\n-----\n***%s***\n-----", data);
  // DEBUG_FN(debug_print_bytes(data));

  if ((parse_result = CommandPayload_create(&payload, data)) !=
      PARSE_RESULT_OK) {
    goto failure;
  }
  DEBUG_LOG(LOG_LEVEL_TRACE, "Line count: %i\n=====", payload.lines.len);
  for (int i = 0; i < payload.lines.len; i++) {
    DEBUG_LOG(LOG_LEVEL_TRACE, "[%s]", payload.lines.arr[i]);
  }
  DEBUG_LOG(LOG_LEVEL_TRACE, "=====");

  if (payload.lines.len > 0) {
    parse_result = check_command_result(ArrayCharPtr_get(&payload.lines, 0));
    if (parse_result != PARSE_RESULT_COMMAND_RESULT_NOT_FOUND) {
      if (parse_result == PARSE_RESULT_OK) {
        goto success;
      }
      goto failure;
    }
  } else {
    parse_result = PARSE_RESULT_NO_DATA;
    goto failure;
  }

  result->cmd = request->cmd;
  result->exec_type = request->exec_type;
  result->args = request->args;
  if (request->parse_response != NULL) {
    parse_result = request->parse_response(request, result, &payload);
  }

  if (parse_result != PARSE_RESULT_OK) {
    goto failure;
  }

  if (request->skip_command_result_check) {
    goto success;
  }

  parse_result = check_command_result(
    ArrayCharPtr_get(&payload.lines, payload.lines.len - 1));
  if (parse_result == PARSE_RESULT_OK) {
    goto success;
  } else {
    goto failure;
  }

failure:
  result->success = false;
  goto end;

success:
  result->success = true;
  goto end;

end:
  CommandPayload_free(&payload);
  return parse_result;
}

struct ExecutionResult
serial_send_at_command(struct sp_port* port, struct CommandRequest* command)
{
  struct ExecutionResult result = { .type = EXECUTION_RESULT_OK,
                                    .context = NULL };
  char command_buf[BUFSIZE];
  size_t command_len;
  DEBUG_LOG(LOG_LEVEL_TRACE, "Formatting command...");
  enum FormatResult format_result =
    format_at_command(command_buf, sizeof(command_buf), &command_len, command);

  if (format_result != FORMAT_RESULT_OK) {
    result.context = g_FormatResult_messages[format_result];
    result.type = EXECUTION_RESULT_ERR_FORMAT;
    return result;
  }

  DEBUG_LOG(LOG_LEVEL_INFO, "Sending command: %s", command_buf);
  int n_written = sp_blocking_write(port, command_buf, command_len, 200);
  if (n_written < 0) {
    result.type = EXECUTION_RESULT_ERR_SERIAL;
    result.context = "write error";
    return result;
  }

  return result;
}

struct ExecutionResult
serial_read_at_command(struct sp_port* port,
                       const struct CommandRequest* command_request,
                       struct CommandResult* command_result)
{
  struct ExecutionResult execution_result = { .type = EXECUTION_RESULT_OK,
                                              .context = NULL };
  char buf[BUFSIZE] = {};

  int num_read = serial_read(port, buf, sizeof(buf), command_request->timeout);
  if (num_read < 0) {
    execution_result.type = EXECUTION_RESULT_ERR_SERIAL;
    execution_result.context = "Read error";
    return execution_result;
  } else if (num_read == 0) {
    execution_result.type = EXECUTION_RESULT_ERR_DATA;
    execution_result.context = "Received no data from modem";
    return execution_result;
  }
  buf[sizeof(buf) - 1] = '\0';

  enum ParseResult parse_result =
    parse_command_response(command_request, command_result, buf);
  if (parse_result != PARSE_RESULT_OK) {
    execution_result.type = EXECUTION_RESULT_ERR_PARSE;
    execution_result.context = ParseResult_messages[parse_result];
    return execution_result;
  }

  return execution_result;
}

struct ExecutionResult
serial_execute_command(struct sp_port* port,
                       struct CommandRequest* command,
                       struct CommandResult* result)
{
  struct ExecutionResult execution_result;
  execution_result = serial_send_at_command(port, command);
  if (execution_result.type == EXECUTION_RESULT_OK) {
    execution_result = serial_read_at_command(port, command, result);
  }
  if (execution_result.type == EXECUTION_RESULT_OK) {
    DEBUG_LOG(LOG_LEVEL_INFO,
              "Command execution result: %s.",
              ExecutionResultType_messages[execution_result.type]);
  } else {
    DEBUG_LOG(LOG_LEVEL_ERROR,
              "Command execution result: %s: %s.",
              ExecutionResultType_messages[execution_result.type],
              execution_result.context);
  }
  return execution_result;
};
