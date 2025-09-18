#include "commands/cmgs.h"
#include "parsing.h"

#include <assert.h>
#include <stdio.h>

enum ParseResult
parse_at_cmd_cmgs(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdArgsCMGS* args = request->args;
  struct AtCmdResponseCMGS* response;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_READ:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_WRITE:
      BEGIN_LINE_PARSE(payload->lines.arr[0]);
      REQUIRED(check_string_g("> ", "\r\n"));
      FINISH_LINE_PARSE();
      break;
    case CMD_EXEC_TYPE_RAW:
      BEGIN_LINE_PARSE(payload->lines.arr[0]);
      ALLOC_RESPONSE(result, response, struct AtCmdResponseCMGS, NULL);
      REQUIRED(HEADER(request));
      REQUIRED(INT(response, write, mr));
      FINISH_LINE_PARSE();
      break;
    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult
format_args_at_cmd_cmgs(const struct CommandRequest* request,
                        char* buf,
                        size_t buf_len)
{
  const struct AtCmdArgsCMGS* args = request->args;
  int n_written;
  enum FormatResult format_result;
  switch (request->exec_type) {
    case CMD_EXEC_TYPE_RAW:
      if (Field_string_value_is_set(&args->sms_text)) {
        n_written =
          snprintf(buf, buf_len, "%s\x1A", args->sms_text.value_string);
        format_result = check_snprinft_result(buf_len, n_written);
      } else {
        return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
      }
      break;
    case CMD_EXEC_TYPE_WRITE:
      if (Field_string_value_is_set(&args->da)) {
        n_written = snprintf(buf, buf_len, "%s", args->da.value_string);
        format_result = check_snprinft_result(buf_len, n_written);
      } else {
        return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
      }
      break;
    default:
      // Should not happen.
      assert(false);
  }

  return format_result;
}
