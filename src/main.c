#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "at_commands.h"
#include "command.h"
#include "command_execution.h"
#include "libserialport.h"
#include "utils/containers.h"
#include "utils/debug.h"

void test_get_phone_number(struct sp_port *port) {
  struct CommandRequest request;
  struct CommandResult result;
  
  #include "commands/cnum.h"
  command_init(&request, &result, AT_CMD_ATpCNUM, CMD_EXEC_TYPE_EXECUTE, NULL);
  serial_execute_command(port, &request, &result);

  bool number_parsed = false;
  char number[16];
  if (result.success) {
    struct AtCmdResponseCNUM *response = result.response;
    struct Field response_number = response->execute.number;
    if (Field_string_value_is_set(&response_number)) {
      strcpy(number, response_number.value_string);
      number_parsed = true;
    }
  }
  CommandResult_free(&result);
  if (number_parsed) {
    DEBUG_LOG(LOG_LEVEL_DEBUG, "Phone number via CNUM: %s", number);
  } else {
    DEBUG_LOG(LOG_LEVEL_ERROR, "Failed to parse phone number via CNUM.");
  }
  number_parsed = false;

#include "commands/cpbs.h"
  struct AtCmdArgsCPBS args_cpbs;
  ARGS_SET_STRING(args_cpbs, storage, "\"SM\"");
  command_init(
    &request, &result, AT_CMD_ATpCPBS, CMD_EXEC_TYPE_WRITE, &args_cpbs);
  serial_execute_command(port, &request, &result);
  if (!result.success) {
    goto end;
  }
  CommandResult_free(&result);

#include "commands/cpbr.h"
  struct AtCmdArgsCPBR args_cpbr;
  ARGS_SET_INTEGER(args_cpbr, index1, 1);
  command_init(
    &request, &result, AT_CMD_ATpCPBR, CMD_EXEC_TYPE_WRITE, &args_cpbr);
  serial_execute_command(port, &request, &result);

  if (result.success) {
    struct AtCmdResponseCPBR *response = result.response;
    struct Field response_number = response->write.number;
    if (Field_string_value_is_set(&response_number)) {
      strcpy(number, response_number.value_string);
      number_parsed = true;
      goto end;
    }
  }
  CommandResult_free(&result);

  end:
  if (number_parsed) {
    DEBUG_LOG(LOG_LEVEL_DEBUG, "Phone number via CPBS: %s", number);
  } else {
    DEBUG_LOG(LOG_LEVEL_ERROR, "Failed to parse phone number via CPBS.");
  }
  CommandResult_free(&result);
}

int
main(int argc, char* argv[])
{
  int ret;
  struct sp_port *port;
  printf("Port: %s\n", argv[1]);
  ret = sp_get_port_by_name(argv[1], &port);
  if (ret == SP_OK) {
    ret = serial_init_port(port);
  }
  if (ret != SP_OK) {
    DEBUG_LOG(LOG_LEVEL_ERROR, "Port error.");
  } 

  struct CommandRequest request;
  struct CommandResult result;

  command_init(&request, &result, AT_CMD_ATE, CMD_EXEC_TYPE_BASIC, "0");
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCGDCONT, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
#include "commands/cgdcont.h"
  if (result.success) {
    struct AtCmdResponseCGDCONT* r = result.response;
    struct ArrayGeneric* c = &r->read.contexts;
    for (int i = 0; i < c->max_len; i++) {
      struct AtCmdCGDCONTContext* co = ArrayGeneric_get(c, i);
      if (Field_string_value_is_set(&co->APN)) {
        printf("APN: %s\n", co->APN.value_string);
      }
    }
  }
  CommandResult_free(&result);

  command_init(
    &request, &result, AT_CMD_ATpQINISTAT, CMD_EXEC_TYPE_EXECUTE, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/qeng.h"
  struct AtCmdArgsQENG args_qeng;
  ARGS_SET_STRING(args_qeng, cell_type, "\"neighbourcell\"");
  command_init(
    &request, &result, AT_CMD_ATpQENG, CMD_EXEC_TYPE_WRITE, &args_qeng);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  ARGS_SET_STRING(args_qeng, cell_type, "\"servingcell\"");
  command_init(
    &request, &result, AT_CMD_ATpQENG, CMD_EXEC_TYPE_WRITE, &args_qeng);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpQSIMSTAT, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(
    &request, &result, AT_CMD_ATpQNWINFO, CMD_EXEC_TYPE_EXECUTE, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCPBS, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  test_get_phone_number(port);

#include "commands/csms.h"
  struct AtCmdArgsCSMS args_csms;
  ARGS_SET_INTEGER(args_csms, service, 1);
  command_init(
    &request, &result, AT_CMD_ATpCSMS, CMD_EXEC_TYPE_WRITE, &args_csms);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/cmgf.h"
  struct AtCmdArgsCMGF args_cmgf;
  ARGS_SET_INTEGER(args_cmgf, mode, 1);
  command_init(
    &request, &result, AT_CMD_ATpCMGF, CMD_EXEC_TYPE_WRITE, &args_cmgf);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

#include "commands/cmgs.h"
  struct AtCmdArgsCMGS args_cmgs;
  ARGS_SET_STRING(args_cmgs, da, "\"+37062155400\"");
  ARGS_SET_STRING(args_cmgs, sms_text, "Testas is modemo.");
  command_init(
    &request, &result, AT_CMD_ATpCMGS, CMD_EXEC_TYPE_WRITE, &args_cmgs);
  request.skip_command_result_check = true;
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);
  command_init(
    &request, &result, AT_CMD_ATpCMGS, CMD_EXEC_TYPE_RAW, &args_cmgs);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCOPS, CMD_EXEC_TYPE_READ, NULL);
  serial_execute_command(port, &request, &result);
  CommandResult_free(&result);

  command_init(&request, &result, AT_CMD_ATpCOPS, CMD_EXEC_TYPE_TEST, NULL);
  serial_execute_command(port, &request, &result);

#include "commands/cops.h"
  if (result.success) {
    struct AtCmdResponseCOPS* response = result.response;
    struct ArrayGeneric operators = response->test.operators;
    for (int i = 0; i < operators.len; i++) {
      struct AtCmdCOPSOperator* operator= ArrayGeneric_get(&operators, i);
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
