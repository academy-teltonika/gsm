#include "commands/cmgf.h"
#include "command.h"
#include "parsing.h"

enum ParseResult parse_at_cmd_cmgf(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseCMGF *response;

  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    // No response. 
    break;
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult format_args_at_cmd_cmgf(const struct CommandRequest *request, char *buf,
                                           size_t buf_len) {
  const struct AtCmdArgsCMGF *args = request->args;
  if (!Field_integer_value_is_set(&args->mode)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written = snprintf(buf, buf_len, "%i", args->mode.value_int);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
