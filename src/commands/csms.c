#include "commands/csms.h"
#include "parsing.h"

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseCSMS* response = result->response;
  switch (result->exec_type) {
    case CMD_EXEC_TYPE_READ:
      Field_free(&response->read.service);
      break;
    default:
      assert(false);
  }
}

enum ParseResult
parse_at_cmd_csms(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdResponseCSMS* response;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_READ:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_WRITE:
      ALLOC_RESPONSE(result, response, struct AtCmdResponseCSMS, NULL);
      response = result->response;
      BEGIN_LINE_PARSE(payload->lines.arr[0]);
      REQUIRED(HEADER(request));
      REQUIRED(INT(response, write, mt));
      REQUIRED(INT(response, write, mo));
      REQUIRED(INT(response, write, bm));
      FINISH_LINE_PARSE();
      break;
    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult
format_args_at_cmd_csms(const struct CommandRequest* request,
                        char* buf,
                        size_t buf_len)
{
  const struct AtCmdArgsCSMS* args = request->args;
  if (!Field_integer_value_is_set(&args->service)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written = snprintf(buf, buf_len, "%i", args->service.value_int);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
