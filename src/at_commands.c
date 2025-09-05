#include "at_commands.h"
#include "command.h"

#include "commands/qeng.h"
#include "commands/qnwinfo.h"
#include "commands/cops.h"
#include "commands/cpbs.h"
#include "commands/cmgs.h"
#include "commands/csms.h"
#include "commands/cmgf.h"

const struct AtCmdMetadata g_at_cmd_metadata[_AT_CMD_COUNT] = {
    [AT_CMD_ATpQENG] =
        {
            .parse_response = parse_at_cmd_qeng,
            .format_args = format_args_at_cmd_qeng,
        },
    [AT_CMD_ATpCOPS] =
        {
            .parse_response = parse_at_cmd_cops,
        },
    [AT_CMD_ATpQNWINFO] =
        {
            .parse_response = parse_at_cmd_qnwinfo,
        },
    [AT_CMD_ATpCPBS] =
        {
            .parse_response = parse_at_cmd_cpbs,
            .format_args = format_args_at_cmd_cpbs,
        },
    [AT_CMD_ATpCSMS] =
        {
            .parse_response = parse_at_cmd_csms,
            .format_args = format_args_at_cmd_csms,
        },
    [AT_CMD_ATpCMGS] =
        {
            .parse_response = parse_at_cmd_cmgs,
            .format_args = format_args_at_cmd_cmgs,
        },
    [AT_CMD_ATpCMGF] =
        {
            .parse_response = parse_at_cmd_cmgf,
            .format_args = format_args_at_cmd_cmgf,
        },
};
