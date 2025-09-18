#include "serial.h"
#include "libserialport.h"

enum sp_return
serial_init_port(struct sp_port* port)
{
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
  if ((result = sp_flush(port, SP_BUF_INPUT)) != SP_OK) {
    return result;
  }

  return result;
}

enum sp_return
serial_read(struct sp_port* port, char *buf, size_t buf_len, size_t timeout) {
  size_t total_read = 0;
  int num_read = sp_blocking_read_next(port, buf, buf_len, timeout);
  if (num_read < 0) {
    return num_read;
  }
  if (num_read == 0) {
    return 0;
  }

  while(num_read != 0) {
    total_read += num_read;
    buf += total_read;
    buf_len -= total_read;
    num_read = sp_blocking_read_next(port, buf, buf_len, 10);
    if (num_read < 0) {
      return num_read;   
    }
  }

  return total_read;
}
