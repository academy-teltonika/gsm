#pragma once

#include <libserialport.h>

enum sp_return
serial_init_port(struct sp_port* port);
enum sp_return
serial_read(struct sp_port* port, char *buf, size_t buf_len, size_t timeout);
