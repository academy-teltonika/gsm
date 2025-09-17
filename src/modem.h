#pragma once

enum ModemType {
  MODEM_TYPE_UNKNOWN,
  MODEM_TYPE_QUECTEL_Rx5xQ,
  MODEM_TYPE_QUECTEL_Ex06,
};

enum ModemType get_modem_type(const char *vid, const char *pid);
