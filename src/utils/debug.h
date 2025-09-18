#pragma once

#include <stdio.h>

enum LogLevel
{
  LOG_LEVEL_TRACE,
  LOG_LEVEL_DEBUG,
  LOG_LEVEL_INFO,
  LOG_LEVEL_WARNING,
  LOG_LEVEL_ERROR,
};

void
debug_print_bytes(enum LogLevel level, const char* str, size_t limit);

void
debug_log_set_color(enum LogLevel level);

#ifdef PARSER_DEBUG
#define DEBUG_LOG(level, fmt, ...)                                             \
  debug_log_set_color(level);                                                  \
  printf(fmt, ##__VA_ARGS__);                                                  \
  printf("\033[0m\n");
#else
#define DEBUG_LOG(level, fmt, ...)
#endif

#ifdef PARSER_DEBUG
#define DEBUG_FN(fn) fn
#else
#define DEBUG_FN(fn)
#endif
