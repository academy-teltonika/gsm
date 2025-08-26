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


  // struct at_cmd_qeng_args args = {.cell_type = "\"servingcell\""};
  // struct command command = {
  //     .cmd = AT_CMD_ATI,
  //     .exec_type = CMD_EXEC_TYPE_TEST,
  //     .parse_response = parse_at_cmd_qeng,
  //     .args = &args,
  //     .format_args = format_args_at_cmd_qeng,
  // };
  struct command command = {
      .cmd = AT_CMD_ATI,
      .exec_type = CMD_EXEC_TYPE_EXEC,
      .parse_response = parse_at_cmd_qeng,
  };

  struct command_result result;
  

  serial_execute_command(port, &command, &result);
  // struct at_cmd_qeng_response *resp = result.response;

  sp_close(port);
  sp_free_port(port);

  return 0;
}
