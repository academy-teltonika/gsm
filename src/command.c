#include "command.h"

// AT+QNWINFO

static const struct at_cmd_parameter cmd_ATpQNWINFO_EXEC_param_table[] = {
    {.name = "Act", .type = STRING},
    {.name = "oper", .type = STRING},
    {.name = "band", .type = STRING},
    {.name = "channel", .type = NUMERIC},
    {}};

const struct at_cmd_parameter *cmd_ATpQNWINFO_param_table_links[4] = {
    [AT_CMD_EXEC] = cmd_ATpQNWINFO_EXEC_param_table,
};



// AT+COPS

static const struct at_cmd_parameter cmd_ATpCOPS_TEST_param_table[] = {
    // {
    //     .type = LIST,
    // },
    // {.name = "stat", .type = NUMERIC},
    // {.name = "oper", .type = STRING},
    // {.name = "oper", .type = STRING},
    // {.name = "Act"} // Todo: Optional.
};

static const struct at_cmd_parameter cmd_ATpCOPS_READ_param_table[] = {
    {.name = "mode", .type = NUMERIC},
    {.name = "format", .type = NUMERIC, .is_optional = true},
    {.name = "oper", .type = STRING, .is_optional = true},
    {.name = "Act", .type = NUMERIC, .is_optional = true},
    {}};

const struct at_cmd_parameter *cmd_ATpCOPS_param_table_links[4] = {
    [AT_CMD_TEST] = cmd_ATpCOPS_TEST_param_table,
    [AT_CMD_READ] = cmd_ATpCOPS_READ_param_table,
};



// Commands

const char *at_command_strings[_CMD_COUNT] = {
    [CMD_AT] = "AT",
    [CMD_ATpQNWINFO] = "AT+QNWINFO",
    [CMD_ATpCOPS] = "AT+COPS",
};

const struct at_cmd_parameter **at_cmd_table[_CMD_COUNT] = {
    [CMD_ATpQNWINFO] = cmd_ATpQNWINFO_param_table_links,
    [CMD_ATpCOPS] = cmd_ATpCOPS_param_table_links,
  };

