#pragma once
#include "command.h"

enum FormatResult
format_args_simple(const struct CommandRequest* request,
                     char* buf,
                     size_t buf_len);
