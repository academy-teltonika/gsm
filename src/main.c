#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "at_commands.h"
#include "command.h"
#include "command_execution.h"
#include "libserialport.h"
#include "utils/containers.h"

int main(int argc, char *argv[]) {
  int ret;
  struct sp_port *port;
  printf("Port: %s\n", argv[1]);
  ret = sp_get_port_by_name(argv[1], &port);
  if (ret == SP_OK) {
    ret = serial_init_port(port);
  }
  if (ret == SP_OK) {
    ret = sp_flush(port, SP_BUF_INPUT);
  }
  if (ret == SP_OK) {
    printf("Port Ok!\n");
  } else {
    printf("Port err: %i\n", ret);
    return ret;
  }

  struct CommandRequest request;
  struct CommandResult result;

  command_init(&request, &result, AT_CMD_ATpCGDCONT, CMD_EXEC_TYPE_READ,
               NULL);
  serial_execute_command(port, &request, &result);
  #include "commands/cgdcont.h"
  if (result.success) {
    struct AtCmdResponseCGDCONT *r = result.response;
    struct ArrayGeneric *c = &r->read.contexts;
    for (int i = 0; i < c->max_len; i++) {
      struct AtCmdCGDCONTContext *co = ArrayGeneric_get(c, i);
      if (Field_string_value_is_set(&co->APN)) {
        printf("APN: %s\n", co->APN.value_string);
      }
    }
  }
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpQINISTAT, CMD_EXEC_TYPE_EXECUTE,
               NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/qeng.h"
  struct AtCmdArgsQENG args_qeng;
  ARGS_SET_STRING(args_qeng, cell_type, "\"neighbourcell\"");
  command_init(&request, &result, AT_CMD_ATpQENG, CMD_EXEC_TYPE_WRITE,
               &args_qeng);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  ARGS_SET_STRING(args_qeng, cell_type, "\"servingcell\"");
  command_init(&request, &result, AT_CMD_ATpQENG, CMD_EXEC_TYPE_WRITE,
               &args_qeng);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpQSIMSTAT, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpQNWINFO, CMD_EXEC_TYPE_EXECUTE,
               NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/cpbs.h"
  struct AtCmdArgsCPBS args_cpbs;
  ARGS_SET_STRING(args_cpbs, storage, "\"ON\"");
  command_init(&request, &result, AT_CMD_ATpCPBS, CMD_EXEC_TYPE_WRITE,
               &args_cpbs);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCPBS, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/csms.h"
  struct AtCmdArgsCSMS args_csms;
  ARGS_SET_INTEGER(args_csms, service, 1);
  command_init(&request, &result, AT_CMD_ATpCSMS, CMD_EXEC_TYPE_WRITE,
               &args_csms);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/cmgf.h"
  struct AtCmdArgsCMGF args_cmgf;
  ARGS_SET_INTEGER(args_cmgf, mode, 1);
  command_init(&request, &result, AT_CMD_ATpCMGF, CMD_EXEC_TYPE_WRITE,
               &args_cmgf);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/cmgs.h"
  struct AtCmdArgsCMGS args_cmgs;
  ARGS_SET_STRING(args_cmgs, da, "\"+37062155400\"");
  ARGS_SET_STRING(args_cmgs, sms_text, "Testas is modemo.");
  command_init(&request, &result, AT_CMD_ATpCMGS, CMD_EXEC_TYPE_WRITE,
               &args_cmgs);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);
  command_init(&request, &result, AT_CMD_ATpCMGS, CMD_EXEC_TYPE_RAW,
               &args_cmgs);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCNUM, CMD_EXEC_TYPE_EXECUTE, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCOPS, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCOPS, CMD_EXEC_TYPE_TEST, NULL);
  request.timeout = 40 * 1000;
  serial_execute_command(port, &request, &result);

#include "commands/cops.h"
  if (result.success) {
    struct AtCmdResponseCOPS *response = result.response;
    struct ArrayGeneric operators = response->test.operators;
    for (int i = 0; i < operators.len; i++) {
      struct AtCmdCOPSOperator *operator= ArrayGeneric_get(&operators, i);
      if (Field_string_value_is_set(&operator->oper_long)) {
        printf("Name = %s\n", operator->oper_long.value_string);
      }
    }
  }
  CommandResult_free(&result);

  sp_close(port);
  sp_free_port(port);

  return 0;
}
