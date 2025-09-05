#include "commands/cmgs.h"
#include "command.h"
#include "parsing.h"
#include <stdio.h>

enum ParseResult parse_at_cmd_cmgs(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdArgsCMGS *args = request->args;
  struct AtCmdResponseCMGS *response;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    BEGIN(payload->lines.arr[0]);
    if (Field_string_is_set(&args->message)) {
      ALLOC_RESPONSE(result, struct AtCmdResponseCMGS, NULL);
      response = result->response;
      REQUIRED(HEADER(request));
      REQUIRED(INT(response, write, mr));
    } else if (Field_string_is_set(&args->da)) {
      REQUIRED(check_string("> ", "\r\n"));
    }
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult format_args_at_cmd_cmgs(const void *args, char *buf,
                                          size_t buf_len) {
  const struct AtCmdArgsCMGS *cmd_args = args;
  int n_written;
  enum FormatResult format_result;
  if (Field_string_is_set(&cmd_args->message)) {
    n_written = snprintf(buf, buf_len, "%s\x1A", cmd_args->message.value_string);
    format_result = check_snprinft_result(buf_len, n_written);
  } else if (Field_string_is_set(&cmd_args->da)) {
    n_written = snprintf(buf, buf_len, "%s", cmd_args->da.value_string);
    format_result = check_snprinft_result(buf_len, n_written);
  } else {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
