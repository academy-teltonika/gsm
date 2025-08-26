#pragma once

#include "serial.h"
#include "command.h"

int serial_execute_command(struct sp_port *port, struct command *command,
                           struct command_result *result);
