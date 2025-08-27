#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "command.h"
#include "command_execution.h"
#include "serial.h"

#include "commands/qeng.h"

int main(int argc, char *argv[]) {

  struct sp_port *port;
  printf("Port: %s\n", argv[1]);
  if (sp_get_port_by_name(argv[1], &port) != SP_OK) {
    return 1;
  }
  int ret;
  if ((ret = serial_init_port(port)) != SP_OK) {
    printf("Err: %i\n", ret);
    return ret;
  }
  printf("Port Ok!\n");

  struct at_cmd_qeng_response response_qeng = {};
  struct command_result result_qeng = {.response = &response_qeng};
  struct at_cmd_qeng_args args = {.cell_type = "\"servingcell\""};
  struct command command_qeng = {
      .cmd = AT_CMD_ATpQENG,
      .exec_type = CMD_EXEC_TYPE_WRITE,
      .parse_response = parse_at_cmd_qeng,
      .args = &args,
      .format_args = format_args_at_cmd_qeng,
  };
  serial_execute_command(port, &command_qeng, &result_qeng);
  debug_print(result_qeng.response);

  // struct command command_ati = {
  //     .cmd = AT_CMD_ATI,
  //     .exec_type = CMD_EXEC_TYPE_EXEC,
  // };
  // struct command_result result_ati;
  // serial_execute_command(port, &command_ati, &result_ati);


  

  sp_close(port);
  sp_free_port(port);

  return 0;
}
