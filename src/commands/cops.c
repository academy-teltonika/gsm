#include "commands/cops.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"
#include "utils/containers.h"

static void free_response(struct CommandResult *result) {
  struct AtCmdResponseCOPS *response = result->response;

  switch (result->exec_type) {

  case CMD_EXEC_TYPE_READ:
    Field_free(&response->read.oper);
    break;
  case CMD_EXEC_TYPE_TEST:
    Field_free(&response->test.supported_formats);
    Field_free(&response->test.supported_modes);
    ArrayGeneric_free(&response->test.operators);
    break;
  default:
    assert(false);
  }
}

static void free_operator(void *operator) {
  struct AtCmdCOPSOperator *op = operator;
  Field_free(&op->oper_long);
  Field_free(&op->oper_short);
  Field_free(&op->oper_numeric);
}

static void parse_test(const struct CommandRequest *request,
                       struct CommandResult *result,
                       struct CommandPayload *payload) {
  char *line = payload->lines.arr[0];
  struct AtCmdResponseCOPS *response;
  BEGIN_LINE_PARSE(line);
  REQUIRED(HEADER(request));
  ALLOC_RESPONSE(result, response, struct AtCmdResponseCOPS, free_response);

  size_t list_member_count;
  REQUIRED(count_list_members_g(",,", &list_member_count));
  struct ArrayGeneric *operators = &response->test.operators;
  if (ArrayGeneric_reserve(operators, list_member_count,
                           sizeof(struct AtCmdCOPSOperator), free_operator)) {
    g_parse_result = PARSE_RESULT_OUT_OF_MEMORY;
    return;
  }
  for (int i = 0; i < list_member_count; i++) {
    char *list_member;
    // TODO: This should return on error, not just break out.
    REQUIRED(get_list_member_g(&list_member));
    struct AtCmdCOPSOperator *operator= ArrayGeneric_get(operators, i);
    ArrayGeneric_increment(operators);
    REQUIRED(get_int(&list_member, &operator->stat, "stat"));
    REQUIRED(get_string(&list_member, &operator->oper_long, "oper_long"));
    REQUIRED(get_string(&list_member, &operator->oper_short, "oper_short"));
    REQUIRED(get_string(&list_member, &operator->oper_numeric, "oper_numeric"));
    OPTIONAL(get_int(&list_member, &operator->oper_numeric, "Act"));
  }

  // TODO: These are not strings, but range lists.
  REQUIRED(STR(response, test, supported_modes));
  REQUIRED(STR(response, test, supported_formats));
  FINISH_LINE_PARSE();
}

enum ParseResult parse_at_cmd_cops(const struct CommandRequest *request,
                                   struct CommandResult *result,
                                   struct CommandPayload *payload) {
  struct AtCmdResponseCOPS *response;
  struct AtCmdArgsCOPS *args = request->args;

  CHECK_RESULT_LINE(0);
  switch (request->exec_type) {
  case CMD_EXEC_TYPE_TEST:
    parse_test(request, result, payload);
    break;
  case CMD_EXEC_TYPE_READ:
    ALLOC_RESPONSE(result, response, struct AtCmdResponseCOPS, free_response);
    BEGIN_LINE_PARSE(payload->lines.arr[0]);
    REQUIRED(HEADER(request));
    REQUIRED(INT(response, read, mode));
    OPTIONAL(INT(response, read, format));
    OPTIONAL(STR(response, read, oper));
    OPTIONAL(INT(response, read, Act));
    FINISH_LINE_PARSE();
    break;
  case CMD_EXEC_TYPE_WRITE:
    // break;
  default:
    assert(false); // Unsupported.
  }
  CHECK_RESULT_LINE(1);
  if (g_parse_result == PARSE_RESULT_OK) {
    result->success = true;
  }

  return g_parse_result;
}
