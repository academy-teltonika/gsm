#pragma once

#include "at_commands.h"
#include "command.h"

struct AtCmdMetadata {
  enum ParseResult (*parse_response)(const struct CommandRequest *,
                                     struct CommandResult *,
                                     struct CommandPayload *);
  enum FormatResult (*format_args)(const struct CommandRequest *, char *, size_t);
  size_t timeout;
  const char *command_string;
};

extern const struct AtCmdMetadata g_at_cmd_metadata[_AT_CMD_COUNT];
