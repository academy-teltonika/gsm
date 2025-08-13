#include <libserialport.h>
#include <stdio.h>
#include <string.h>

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

  char *data = "ATI\r";
  int data_size = strlen(data);
  unsigned int timeout = 1000;
  int result = sp_blocking_write(port, data, data_size, timeout);

  char buf[2000] = {};

  sp_blocking_read(port, buf, sizeof(buf), timeout);
  buf[sizeof(buf) - 1] = '\0';
  printf("%s\n", buf);

  sp_close(port);
  sp_free_port(port);

  return 0;
}
