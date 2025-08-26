#include "serial.h"

enum sp_return serial_init_port(struct sp_port *port) {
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

