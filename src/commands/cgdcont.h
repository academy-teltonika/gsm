#pragma once

#include "command.h"
#include "utils/containers.h"

struct AtCmdArgsCGDCONT
{
  // TODO: unimplemented.
};

struct AtCmdCGDCONTContext
{
  struct Field cid;
  struct Field PDP_type;
  struct Field APN;
  struct Field PDP_addr;
  struct Field data_comp;
  struct Field head_comp;
  struct Field IPv4AddrAlloc;
  struct Field request_type;
};

struct AtCmdResponseCGDCONT
{
  union
  {
    struct
    {
      // TODO.
    } test;
    struct
    {
      struct ArrayGeneric contexts;
    } read;
    struct
    {
      // TODO: unimplemented.
    } write;
  };
};

enum ParseResult
parse_at_cmd_cgdcont(const struct CommandRequest* command,
                     struct CommandResult* result,
                     struct CommandPayload* payload);
enum FormatResult
format_args_at_cmd_cgdcont(const struct CommandRequest* request,
                           char* buf,
                           size_t buf_len);
