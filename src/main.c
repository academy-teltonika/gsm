#include <stdio.h>

#include "command.h"
#include "command_execution.h"

int main(int argc, char *argv[]) {
  int ret;
  struct sp_port *port;
  printf("Port: %s\n", argv[1]);
  if ((ret = sp_get_port_by_name(argv[1], &port)) != SP_OK) {
    return 1;
  }
  if ((ret = serial_init_port(port)) != SP_OK) {
    printf("Err: %i\n", ret);
    return ret;
  }
  printf("Port Ok!\n");

  struct CommandRequest request;
  struct CommandResult result;

  command_init(&request, &result, AT_CMD_ATpQNWINFO, CMD_EXEC_TYPE_EXECUTE,
               NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/qeng.h"
  struct AtCmdArgsQENG args_qeng;
  ARGS_SET_STRING(args_qeng, cell_type, "\"servingcell\"");
  command_init(&request, &result, AT_CMD_ATpQENG, CMD_EXEC_TYPE_WRITE,
               &args_qeng);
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
  struct AtCmdArgsCMGS args_cmgs_da;
  ARGS_SET_STRING(args_cmgs_da, da, "\"+37062155400\"");
  command_init(&request, &result, AT_CMD_ATpCMGS, CMD_EXEC_TYPE_WRITE,
               &args_cmgs_da);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  struct AtCmdArgsCMGS args_cmgs_message;
  ARGS_SET_STRING(args_cmgs_message, message, "\"Testas is modemo.\"");
  command_init(&request, &result, AT_CMD_ATpCMGS, CMD_EXEC_TYPE_WRITE,
               &args_cmgs_message);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);


  sp_close(port);
  sp_free_port(port);

  return 0;
}
