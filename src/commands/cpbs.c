#include "commands/cpbs.h"
#include "parsing.h"

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseCPBS* response = result->response;
  Field_free(&response->read.storage);
}

enum ParseResult
parse_at_cmd_cpbs(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdResponseCPBS* response;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_READ:
      ALLOC_RESPONSE(result, response, struct AtCmdResponseCPBS, free_response);
      BEGIN_LINE_PARSE(payload->lines.arr[0]);
      REQUIRED(HEADER(request));
      REQUIRED(STR(response, read, storage));
      REQUIRED(INT(response, read, used));
      REQUIRED(INT(response, read, total));
      FINISH_LINE_PARSE();
      break;
    case CMD_EXEC_TYPE_WRITE:
      // No response.
      break;
    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult
format_args_at_cmd_cpbs(const struct CommandRequest* request,
                        char* buf,
                        size_t buf_len)
{
  const struct AtCmdArgsCPBS* args = request->args;
  if (!Field_string_value_is_set(&args->storage)) {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  int n_written = snprintf(buf, buf_len, "%s", args->storage.value_string);
  enum FormatResult format_result = check_snprinft_result(buf_len, n_written);
  if (format_result != FORMAT_RESULT_OK) {
    return format_result;
  }

  return FORMAT_RESULT_OK;
}
