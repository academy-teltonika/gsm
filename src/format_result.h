#pragma once

#include <stddef.h>

enum FormatResult
{
  FORMAT_RESULT_OK,
  FORMAT_RESULT_REQUIRED_ARGS_NOT_SET,
  FORMAT_RESULT_BUFFER_TOO_SMALL,
  FORMAT_RESULT_ENCODING_ERROR,
  _FORMAT_RESULT_COUNT,
};

enum FormatResult
check_snprinft_result(size_t buf_len, int n_written);

extern const char* g_FormatResult_messages[_FORMAT_RESULT_COUNT];
