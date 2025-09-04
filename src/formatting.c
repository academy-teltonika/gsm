#include "formatting.h"

enum FormatResult check_snprinft_result(size_t buf_len, int n_written) {
  if (n_written >= buf_len) {
    return FORMAT_RESULT_BUFFER_TOO_SMALL;
  }
  if (n_written < 0) {
    return FORMAT_RESULT_ENCODING_ERROR;
  }

  return FORMAT_RESULT_OK;
}
