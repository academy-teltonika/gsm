#pragma once

#include <stdio.h>

#ifdef PARSER_DEBUG
#define DEBUG_LOG(level, fmt, ...)                                             \
  do {                                                                         \
    switch (level) {                                                           \
    case 0:                                                                    \
      break;                                                                   \
    case 1:                                                                    \
      printf("\033[33m");                                                      \
      break;                                                                   \
    case 2:                                                                    \
      printf("\033[31m");                                                      \
      break;                                                                   \
    }                                                                          \
    printf(fmt, ##__VA_ARGS__);                                                \
    printf("\033[0m");                                                         \
    printf("\n");                                                              \
    while (0)                                                                  \
      ;
#else
#define DEBUG_LOG(level, fmt, ...)
#endif


