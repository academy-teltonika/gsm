#include <libserialport.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

enum sp_return init_port(struct sp_port *port) {
  enum sp_return result = SP_OK;

  if ((result = sp_open(port, SP_MODE_READ_WRITE)) != SP_OK) {
    return result;
  }
  if ((result = sp_set_baudrate(port, 9600)) != SP_OK) {
    return result;
  }
  if ((result = sp_set_bits(port, 8)) != SP_OK) {
    return result;
  }
  if ((result = sp_set_parity(port, SP_PARITY_NONE)) != SP_OK) {
    return result;
  }
  if ((result = sp_set_stopbits(port, 1)) != SP_OK) {
    return result;
  }
  if ((result = sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE)) != SP_OK) {
    return result;
  }

  return result;
}

enum at_command_type {
  CMD_AT,
  CMD_ATI,
  CMD_ATE,
  CMD_ATpCOPS,
  CMD_ATpQNWINFO,
  CMD_ATpQSIMSTAT,
  CMD_ATpQINISTAT,
  CMD_ATpQENG,
  CMD_ATpCGDCONT,
  _CMD_COUNT,
};

const char *at_command_type_strings[_CMD_COUNT] = {
  [CMD_AT] = "AT",
  [CMD_ATpQNWINFO] = "AT+QNWINFO",
};

enum at_cmd_exec_type {
  AT_CMD_TEST,
  AT_CMD_READ,
  AT_CMD_WRITE,
  AT_CMD_EXEC
};

struct at_command {
  enum at_command_type command_type;
  enum at_cmd_exec_type exec_type;
};

enum at_cmd_parameter_type {
  STRING,
  NUMERIC,
  LIST,
};

struct at_cmd_parameter {
  char *name;
  enum at_cmd_parameter_type type;
  struct at_cmd_parameter *param_table;
};

struct at_cmd_parameter_value {
  struct at_cmd_parameter *parameter_type;
  union {
    int integer_val;
    char *string_val;
    struct at_command_parameter_value *list_val;
  };
};

const struct at_cmd_parameter cmd_AT_param_table[] = {
  {}
};

const struct at_cmd_parameter cmd_ATpQNWINFO_EXEC_param_table[] = {
  {.name = "Act", .type = STRING},
  {.name = "oper", .type = STRING},
  {.name = "band", .type = STRING},
  {.name = "channel", .type = NUMERIC},
  {}
};

const struct at_cmd_parameter* cmd_ATpQNWINFO_param_table_links[4] = {
  [AT_CMD_EXEC] = cmd_ATpQNWINFO_EXEC_param_table,
};

const struct at_cmd_parameter** at_cmd_table[_CMD_COUNT] = {
  [CMD_ATpQNWINFO] = cmd_ATpQNWINFO_param_table_links
};

enum at_cmd_result_type {
  AT_RESULT_OK,
  AT_RESULT_ERR,
};

struct at_command_result {
  enum at_cmd_result_type result;
  struct at_cmd_parameter_value *parsed_params;
};

int format_at_command(char **buf, int *buf_len, struct at_command *command) {
  char format_buf[1024];
  const char* at_command_string = at_command_type_strings[command->command_type];
  switch (command->exec_type) {
    case AT_CMD_TEST:
      snprintf(format_buf, sizeof(format_buf), "%s=?", at_command_string);
      break;
    case AT_CMD_READ: 
      snprintf(format_buf, sizeof(format_buf), "%s?", at_command_string);
      break;
    case AT_CMD_WRITE:
      // TODO write.
      snprintf(format_buf, sizeof(format_buf), "%s=%s", at_command_string, "TODO: Not implemented!");
      break;
    case AT_CMD_EXEC:
      snprintf(format_buf, sizeof(format_buf), "%s", at_command_string);
      break;
  }

  int ret_buf_len;
  ret_buf_len = strlen(format_buf) + 1; 
  char* ret_buf = malloc(ret_buf_len);
  if (ret_buf == NULL) {
    return true;
  }
  // Safe, buf's size is determined by null terminator from format_buf, which is always null terminated.
  strcpy(ret_buf, format_buf);
  ret_buf[ret_buf_len - 1] = '\r';

  *buf = ret_buf;
  *buf_len = ret_buf_len;

  return false;  
}

int serial_send_at_command(struct sp_port *port, struct at_command *command) {
  char *command_buf;
  int command_buf_len;
  if (format_at_command(&command_buf, &command_buf_len, command)) {
    printf("Format error");
    return true;
  }

  printf("%i %s\n",command_buf_len, command_buf);
  
  int result = sp_blocking_write(port, command_buf, command_buf_len, 1000);

  free(command_buf);

  return false;
}

bool serial_read_at_command(struct sp_port *port, struct at_command *command) {
  char buf[2000] = {};

  sp_blocking_read(port, buf, sizeof(buf), 1000);
  buf[sizeof(buf) - 1] = '\0';
  printf("%s\n", buf);
  printf("Done\n");

  return true;
}

void execute_command(struct sp_port *port, struct at_command *command) {
  const struct at_cmd_parameter **cmd_exec_type_table =
      at_cmd_table[command->command_type];
  const struct at_cmd_parameter *cmd_param_table =
      cmd_exec_type_table[command->exec_type];
  serial_send_at_command(port, command);
  serial_read_at_command(port, command);
};

int main(int argc, char *argv[]) {

  struct sp_port *port;
  printf("Port: %s\n", argv[1]);
  if (sp_get_port_by_name(argv[1], &port) != SP_OK) {
    return 1;
  }
  int ret;
  if ((ret = init_port(port)) != SP_OK) {
    printf("Err: %i\n", ret);
    return ret;
  }
  printf("Port Ok!\n");

  struct at_command command = {.command_type = CMD_ATpQNWINFO, .exec_type = AT_CMD_EXEC};
  execute_command(port, &command);

  sp_close(port);
  sp_free_port(port);

  return 0;
}
