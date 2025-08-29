#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "command.h"
#include "command_execution.h"
#include "serial.h"

#include "commands/at_commands.h"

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


  struct command_request request_qnwinfo;
  struct command_result result_qnwinfo;
  command_request_result_init(&request_qnwinfo, &result_qnwinfo,
                              AT_CMD_ATpQNWINFO, CMD_EXEC_TYPE_EXECUTE, NULL);
  serial_execute_command(port, &request_qnwinfo, &result_qnwinfo);
  command_result_free(&result_qnwinfo);


  struct command_request request_qeng;
  struct command_result result_qeng;
  struct at_cmd_args_qeng args_qeng = {.cell_type = "\"servingcell\""};
  ret = command_request_result_init(&request_qeng, &result_qeng, AT_CMD_ATpQENG,
                               CMD_EXEC_TYPE_WRITE, &args_qeng);
  serial_execute_command(port, &request_qeng, &result_qeng);
  command_result_free(&result_qeng);

  sp_close(port);
  sp_free_port(port);

  return 0;
}
