#include "commands/qnwinfo.h"
#include "parsing.h"

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseQNWINFO* response = result->response;
  Field_free(&response->execute.Act);
  Field_free(&response->execute.oper);
  Field_free(&response->execute.band);
}

enum ParseResult
parse_at_cmd_qnwinfo(const struct CommandRequest* request,
                     struct CommandResult* result,
                     struct CommandPayload* payload)
{
  struct AtCmdResponseQNWINFO* response;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      // TODO: Unimplemented.
      break;
    case CMD_EXEC_TYPE_EXECUTE:
      ALLOC_RESPONSE(
        result, response, struct AtCmdResponseQNWINFO, free_response);
      response = result->response;
      BEGIN_LINE_PARSE(payload->lines.arr[0]);
      REQUIRED(HEADER(request));
      REQUIRED(STR(response, execute, Act));
      REQUIRED(STR(response, execute, oper));
      REQUIRED(STR(response, execute, band));
      REQUIRED(INT(response, execute, channel));
      FINISH_LINE_PARSE();
      break;
    default:
      assert(false); // Unsupported.
  }

  return g_parse_result;
}
