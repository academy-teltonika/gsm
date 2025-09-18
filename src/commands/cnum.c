#include "commands/cnum.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"
#include "utils/debug.h"

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseCNUM* response = result->response;
  Field_free(&response->execute.alpha);
  Field_free(&response->execute.number);
}

enum ParseResult
parse_at_cmd_cnum(const struct CommandRequest* request,
                  struct CommandResult* result,
                  struct CommandPayload* payload)
{
  struct AtCmdResponseCNUM* response;
  int token_count;
  char* line = payload->lines.arr[0];

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_EXECUTE:
      ALLOC_RESPONSE(result, response, struct AtCmdResponseCNUM, free_response);
      BEGIN_LINE_PARSE(line);
      REQUIRED(HEADER(request));

      OPTIONAL(check_empty_token_g());
      if (g_parse_result == PARSE_RESULT_NO_MATCH) {
        REQUIRED(STR(response, execute, alpha));
      }
      REQUIRED(STR(response, execute, number));
      REQUIRED(INT(response, execute, type));

      FINISH_LINE_PARSE();
      break;
    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}
