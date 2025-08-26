#include "command.h"
#include "utils/containers.h"
#include <stddef.h>
#include <stdlib.h>

const char *at_command_strings[_AT_CMD_COUNT] = {
    [AT_CMD_ATI] = "ATI",
    [AT_CMD_ATpQNWINFO] = "AT+QNWINFO",
    [AT_CMD_ATpCOPS] = "AT+COPS",
    [AT_CMD_ATpCNUM] = "AT+CNUM",
    [AT_CMD_ATpQENG] = "AT+QENG",
};

int command_payload_reserve(struct command_payload *payload, size_t max_lines) {
    if (array_char_ptr_reserve(&payload->lines, max_lines)) {
        return 1;
    }
    return 0;
}

void command_payload_free(struct command_payload *payload) {
    array_char_ptr_free(&payload->lines);
}
