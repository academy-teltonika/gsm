#pragma once

#include "command.h"
#include "serial.h"

extern const char* ExecutionResultType_messages[];

enum ExecutionResultType
{
  EXECUTION_RESULT_OK,
  EXECUTION_RESULT_ERR_PARSE,
  EXECUTION_RESULT_ERR_FORMAT,
  EXECUTION_RESULT_ERR_SERIAL,
  EXECUTION_RESULT_ERR_DATA,
};

struct ExecutionResult
{
  enum ExecutionResultType type;
  const char* context;
};

struct ExecutionResult
serial_execute_command(struct sp_port* port,
                       struct CommandRequest* command,
                       struct CommandResult* result);
