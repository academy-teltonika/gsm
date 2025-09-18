#include "commands/cpbr.h"
#include "command.h"
#include "format_result.h"
#include "parsing.h"
#include "utils/containers.h"

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseCPBR* response = result->response;
}

enum ParseResult
parse_at_cmd_cpbr(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdResponseCPBR* response;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      assert(false); // Unimplemented.
      break;
    case CMD_EXEC_TYPE_WRITE:
      // TODO: This can return an array of numbers.
      ALLOC_RESPONSE(result, response, struct AtCmdResponseCPBR, free_response);
      BEGIN_LINE_PARSE(ArrayCharPtr_get(&payload->lines, 0));
      REQUIRED(HEADER(request));
      REQUIRED(INT(response, write, index1));
      REQUIRED(STR(response, write, number));
      REQUIRED(INT(response, write, type));
      REQUIRED(STR(response, write, text));
      FINISH_LINE_PARSE();
      break;
    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}

enum FormatResult
format_args_at_cmd_cpbr(const struct CommandRequest* request,
                        char* buf,
                        size_t buf_len)
{
  const struct AtCmdArgsCPBR* args = request->args;
  enum FormatResult result = FORMAT_RESULT_OK;

  if (Field_integer_value_is_set(&args->index1)) {
    int n_written = snprintf(buf, buf_len, "%i", args->index1.value_int);
    if (check_snprinft_result(buf_len, n_written)) {
      return result;
    }
  } else {
    return FORMAT_RESULT_REQUIRED_ARGS_NOT_SET;
  }

  return result;
}
