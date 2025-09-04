#pragma once

#include <stddef.h>

enum FormatResult {
  FORMAT_RESULT_OK,
  FORMAT_RESULT_REQUIRED_ARGS_NOT_SET,
  // FORMAT_RESULT_OUT_OF_MEMORY,
  FORMAT_RESULT_BUFFER_TOO_SMALL,
  FORMAT_RESULT_ENCODING_ERROR,
};

enum FormatResult check_snprinft_result(size_t buf_len, int n_written);
