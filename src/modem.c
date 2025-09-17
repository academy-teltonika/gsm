#include "modem.h"
#include <string.h>

enum ModemType get_modem_type(const char *vid, const char *pid) {
  if (strcmp(vid, "") == 0 && strcmp(pid, "")) {
    return MODEM_TYPE_QUECTEL_Ex06;
  } else if (strcmp(vid, "") == 0 && strcmp(pid, "")) {
    return MODEM_TYPE_QUECTEL_Rx5xQ;
  } else {
    return MODEM_TYPE_UNKNOWN;
  }
}
