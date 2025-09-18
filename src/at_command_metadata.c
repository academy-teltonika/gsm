#include "at_command_metadata.h"
#include "commands/cgdcont.h"
#include "commands/cmgf.h"
#include "commands/cmgs.h"
#include "commands/cnum.h"
#include "commands/cops.h"
#include "commands/cpbs.h"
#include "commands/cpbr.h"
#include "commands/csms.h"
#include "commands/qeng.h"
#include "commands/qinistat.h"
#include "commands/qnwinfo.h"
#include "commands/qsimstat.h"

const struct AtCmdMetadata g_at_cmd_metadata[_AT_CMD_COUNT] = {
    // General
    [AT_CMD_AT] =
        {
            .command_string = "AT",
            .timeout = 300,
        },
    [AT_CMD_ATI] =
        {
            .command_string = "ATI",
            .timeout = 300,
        },
    [AT_CMD_ATE] =
        {
            .command_string = "ATE",
            .timeout = 300,
        },

    // SIM
    [AT_CMD_ATpQSIMSTAT] =
        {
            .command_string = "AT+QSIMSTAT",
            .parse_response = parse_at_cmd_qsimstat,
            .timeout = 300,
        },
    [AT_CMD_ATpQINISTAT] =
        {
            .command_string = "AT+QINISTAT",
            .parse_response = parse_at_cmd_qinistat,
            .timeout = 300,
        },

    // Network
    [AT_CMD_ATpCOPS] =
        {
            .command_string = "AT+COPS",
            .parse_response = parse_at_cmd_cops,
            .timeout = 180 * 1000
        },
    [AT_CMD_ATpQNWINFO] =
        {
            .command_string = "AT+QNWINFO",
            .parse_response = parse_at_cmd_qnwinfo,
            .timeout = 300,
        },
    [AT_CMD_ATpQENG] =
        {
            .command_string = "AT+QENG",
            .parse_response = parse_at_cmd_qeng,
            .format_args = format_args_at_cmd_qeng,
            .timeout = 5000 // Actually - varies
        },

    // Phonebook
    [AT_CMD_ATpCNUM] =
        {
            .command_string = "AT+CNUM",
            .parse_response = parse_at_cmd_cnum,
            .timeout = 300,
        },
    [AT_CMD_ATpCPBS] =
        {
            .command_string = "AT+CPBS",
            .parse_response = parse_at_cmd_cpbs,
            .format_args = format_args_at_cmd_cpbs,
            .timeout = 1000,
        },
    [AT_CMD_ATpCPBR] =
        {
            .command_string = "AT+CPBR",
            .parse_response = parse_at_cmd_cpbr,
            .format_args = format_args_at_cmd_cpbr,
            .timeout = 5000,
        },
    [AT_CMD_ATpCPBW] =
        {
            .command_string = "AT+CPBW",
        },

    // SMS
    [AT_CMD_ATpCSMS] =
        {
            .command_string = "AT+CSMS",
            .parse_response = parse_at_cmd_csms,
            .format_args = format_args_at_cmd_csms,
            .timeout = 300,
        },
    [AT_CMD_ATpCMGF] =
        {
            .command_string = "AT+CMGF",
            .parse_response = parse_at_cmd_cmgf,
            .format_args = format_args_at_cmd_cmgf,
            .timeout = 300,
        },
    [AT_CMD_ATpCMGS] =
        {
            .command_string = "AT+CMGS",
            .parse_response = parse_at_cmd_cmgs,
            .format_args = format_args_at_cmd_cmgs,
            .timeout = 120 * 1000,
        },

    // Packet
    [AT_CMD_ATpCGDCONT] = {
        .command_string = "AT+CGDCONT",
        .parse_response = parse_at_cmd_cgdcont,
        .format_args = format_args_at_cmd_cgdcont,
        .timeout = 300,
    }};
