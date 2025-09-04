#pragma once

#include "command.h"

struct AtCmdMetadata {
  enum ParseResult (*parse_response)(const struct CommandRequest *,
                                     struct CommandResult *,
                                     struct CommandPayload *);
  enum FormatResult (*format_args)(const void *, char *, size_t);
};

extern const struct AtCmdMetadata g_at_cmd_metadata[_AT_CMD_COUNT];

