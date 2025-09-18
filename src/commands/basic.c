#include "basic.h"
#include <string.h>

enum FormatResult
format_args_simple(const struct CommandRequest* request,
                     char* buf,
                     size_t buf_len)
{
  const char *args = request->args;
  if (strlen(args) + 1 > buf_len) {
    return FORMAT_RESULT_BUFFER_TOO_SMALL;
  }
  strncpy(buf, args, buf_len);
  return FORMAT_RESULT_OK;
}

