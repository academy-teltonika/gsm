#include "commands/cgdcont.h"
#include "command.h"
#include "parse_result.h"
#include "parsing.h"
#include "utils/containers.h"
#include <assert.h>

static void
free_response(struct CommandResult* result)
{
  struct AtCmdResponseCGDCONT* response = result->response;
}

static void
free_context(void* context)
{
  struct AtCmdCGDCONTContext* ctx = context;
  Field_free(&ctx->PDP_type);
  Field_free(&ctx->APN);
  Field_free(&ctx->PDP_type);
}

static enum ParseResult
parse_read(const struct CommandRequest* request,
           struct CommandResult* result,
           struct CommandPayload* payload)
{
  struct AtCmdResponseCGDCONT* response = result->response;
  struct ArrayGeneric* contexts = &response->read.contexts;

  if (ArrayGeneric_reserve(contexts,
                           payload->lines.len - 1,
                           sizeof(struct AtCmdCGDCONTContext),
                           free_context)) {
    return PARSE_RESULT_OUT_OF_MEMORY;
  }
  for (int i = 0; i < contexts->max_len; i++) {
    struct AtCmdCGDCONTContext* context = ArrayGeneric_get(contexts, i);
    char* line = ArrayCharPtr_get(&payload->lines, i);
    BEGIN_LINE_PARSE(line);
    REQUIRED(HEADER(request));
    REQUIRED(get_int_g(&context->head_comp, "cid"));
    REQUIRED(get_string_g(&context->PDP_type, "PDP_type"));
    REQUIRED(get_string_g(&context->APN, "APN"));
    REQUIRED(get_string_g(&context->PDP_addr, "PDP_addr"));
    REQUIRED(get_int_g(&context->data_comp, "data_comp"));
    REQUIRED(get_int_g(&context->head_comp, "head_comp"));
    REQUIRED(get_int_g(&context->data_comp, "IPV4AddrAlloc"));
    REQUIRED(get_int_g(&context->head_comp, "request_type"));
    FINISH_LINE_PARSE();
    ArrayGeneric_increment(contexts);
  }

  return g_parse_result;
}

enum ParseResult
parse_at_cmd_cgdcont(const struct CommandRequest* request,
                     struct CommandResult* result,
                     struct CommandPayload* payload)
{
  struct AtCmdResponseCOPS* response;
  struct AtCmdArgsCOPS* args = request->args;

  switch (request->exec_type) {
    case CMD_EXEC_TYPE_TEST:
      assert(false);
      break;
    case CMD_EXEC_TYPE_READ:
      ALLOC_RESPONSE(
        result, response, struct AtCmdResponseCGDCONT, free_response);
      parse_read(request, result, payload);
      break;
    case CMD_EXEC_TYPE_WRITE:
      assert(false);
      break;
    default:
      assert(false);
  }

  return g_parse_result;
}

enum FormatResult
format_args_at_cmd_cgdcont(const struct CommandRequest* request,
                           char* buf,
                           size_t buf_len)
{
  assert(false);
};
