#include "format_result.h"

enum FormatResult
check_snprinft_result(size_t buf_len, int n_written)
{
  if (n_written >= buf_len) {
    return FORMAT_RESULT_BUFFER_TOO_SMALL;
  }
  if (n_written < 0) {
    return FORMAT_RESULT_ENCODING_ERROR;
  }

  return FORMAT_RESULT_OK;
}

const char* g_FormatResult_messages[_FORMAT_RESULT_COUNT] = {
  [FORMAT_RESULT_OK] = "ok",
  [FORMAT_RESULT_REQUIRED_ARGS_NOT_SET] = "required args not set",
  [FORMAT_RESULT_BUFFER_TOO_SMALL] = "buffer too small",
  [FORMAT_RESULT_ENCODING_ERROR] = "encoding error",
};
