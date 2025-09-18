#include "utils/debug.h"
#include "command.h"
#include <assert.h>
#include <stdarg.h>
#include <string.h>

void
debug_print_bytes(enum LogLevel level, const char* str, size_t limit)
{
  assert(str != NULL);

  DEBUG_LOG(level, "Bytes:");
  bool is_end = false;
  int i = 0;
  while (true) {
    char char_code[10] = {};
    switch (*str) {
      case '\n':
        strcpy(char_code, "<LF>");
        break;
      case '\r':
        strcpy(char_code, "<CR>");
        break;
      case '\0':
        strcpy(char_code, "<\\0>");
        is_end = true;
        break;
      case ' ':
        strcpy(char_code, "<SPACE>");
        break;
      default:
        char_code[0] = *str;
        break;
    }

    DEBUG_LOG(level, "%.3i - Num: %.3i - Char: [%s]", i, *str, char_code);

    i++;
    str++;

    if (is_end || i - limit == 0) {
      break;
    }
  }
}

void
debug_log_set_color(enum LogLevel level)
{
  switch (level) {
    case LOG_LEVEL_TRACE: // Gray.
      printf("\033[90m");
      break;
    case LOG_LEVEL_DEBUG: // Green.
      printf("\033[32m");
      break;
    case LOG_LEVEL_INFO: // White.
      printf("\033[37m");
      break;
    case LOG_LEVEL_WARNING: // Yellow.
      printf("\033[33m");
      break;
    case LOG_LEVEL_ERROR: // Red.
      printf("\033[31m");
      break;
  }
}
