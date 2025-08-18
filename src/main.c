#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include <libserialport.h>

#include "command.h"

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


enum at_cmd_result_type {
  AT_RESULT_OK,
  AT_RESULT_ERR,
};

struct at_command_result {
  enum at_cmd_result_type result;
  struct at_cmd_parameter_value *values;
};

int format_at_command(char **buf, int *buf_len, struct at_command *command) {
  char format_buf[1024];
  const char *at_command_string =
      at_command_strings[command->command_type];
  switch (command->exec_type) {
  case AT_CMD_TEST:
    snprintf(format_buf, sizeof(format_buf), "%s=?", at_command_string);
    break;
  case AT_CMD_READ:
    snprintf(format_buf, sizeof(format_buf), "%s?", at_command_string);
    break;
  case AT_CMD_WRITE:
    // TODO write.
    snprintf(format_buf, sizeof(format_buf), "%s=%s", at_command_string,
             "TODO: Not implemented!");
    break;
  case AT_CMD_EXEC:
    snprintf(format_buf, sizeof(format_buf), "%s", at_command_string);
    break;
  }

  int ret_buf_len;
  ret_buf_len = strlen(format_buf) + 1;
  char *ret_buf = malloc(ret_buf_len);
  if (ret_buf == NULL) {
    return true;
  }
  // Safe, buf's size is determined by null terminator from format_buf, which is
  // always null terminated.
  strcpy(ret_buf, format_buf);
  ret_buf[ret_buf_len - 1] = '\r';

  *buf = ret_buf;
  *buf_len = ret_buf_len;

  return false;
}

struct at_cmd_parameter_value *
parse_at_cmd_param(const struct at_cmd_parameter *param) {
  struct at_cmd_parameter_value *value =
      malloc(sizeof(struct at_cmd_parameter_value));

  char *token_start;
  char *token_end = NULL;
  switch (param->type) {
  case END:
    assert(false); // You've screwed up.
  case NUMERIC:
    token_start = strtok(NULL, ",\n\r");
    value->numeric_val = strtol(token_start, &token_end, 10);
    if (token_start == token_end) {
      goto err;
    }
    printf("I=%i\n", value->numeric_val); 
    break;
  case STRING:
    value->string_val = strtok(NULL, ",\"\n\r");
    if (value->string_val == NULL) {
      goto err;
    }
    printf("S=%s\n", value->string_val); 
    break;
  case LIST:
    // TODO Unimplemented.
    break;
  }

  value->parameter_type = param;
  return value;

err:
  free(value);
  return NULL;
}

void parse_at_cmd(struct at_command_result *result,
                  const struct at_command *command,
                  char *command_output_string) {
  const struct at_cmd_parameter *current_param =
      at_cmd_table[command->command_type][command->exec_type];
  size_t param_count = 0;
  struct at_cmd_parameter_value *tmp_param_buf[32] = {};

  if (strchr(command_output_string, '+') != NULL) {
    strtok(command_output_string, " ");
  } else {
    strtok(command_output_string, "\n\r");
  }

  while (current_param->type != END) {
    struct at_cmd_parameter_value *value;
    if ((value = parse_at_cmd_param(current_param)) != NULL) {
      tmp_param_buf[param_count++] = value;
    }
    current_param++;
  }
}

int serial_send_at_command(struct sp_port *port, struct at_command *command) {
  char *command_buf;
  int command_buf_len;
  if (format_at_command(&command_buf, &command_buf_len, command)) {
    printf("Format error");
    return true;
  }

  printf("%i %s\n", command_buf_len, command_buf);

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

  struct at_command_result result;
  parse_at_cmd(&result, command, buf);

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

  struct at_command command = {.command_type = CMD_ATpCOPS,
                               .exec_type = AT_CMD_READ};
  execute_command(port, &command);

  sp_close(port);
  sp_free_port(port);

  return 0;
}
