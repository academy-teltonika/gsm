#include "commands/csms.h"
#include "parsing.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseCSMS *response = result->response;
  switch (result->exec_type) {
  case CMD_EXEC_TYPE_READ:
    Field_free(&response->read.service);
    break;
  default:
    assert(false);
  }
}

enum ParseResult parse_at_cmd_csms(const struct CommandRequest *command,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseCSMS *response;

  switch (command->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_READ:
    // TODO: Unimplemented.
    break;
  case CMD_EXEC_TYPE_WRITE:
    ALLOC_RESPONSE(result, struct AtCmdResponseCSMS, free_response)
    response = result->response;
    BEGIN(payload->lines.arr[0]);
    REQUIRED(skip_string()); // +CSMS // TODO: BUG
    REQUIRED(INT(response, write, mt));
    REQUIRED(INT(response, write, mo));
    // REQUIRED(INT(response, write, bm)); // TODO: BUG
    FINISH();
    break;
  default:
    assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult format_args_at_cmd_csms(const void *args, char *buf,
                                           size_t buf_len) {
  const struct AtCmdArgsCSMS *cmd_args = args;
  if (!Field_integer_is_set(&cmd_args->service)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written = snprintf(buf, buf_len, "%i", cmd_args->service.value_int);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
