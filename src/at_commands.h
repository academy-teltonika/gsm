#pragma once

enum AtCmd {
  // General
  AT_CMD_AT,
  AT_CMD_ATI,
  AT_CMD_ATE,

  // SIM
  AT_CMD_ATpQSIMSTAT,
  AT_CMD_ATpQINISTAT,

  // Network
  AT_CMD_ATpCOPS,
  AT_CMD_ATpQNWINFO,
  AT_CMD_ATpQENG,

  // Phonebook
  AT_CMD_ATpCNUM,
  AT_CMD_ATpCPBS,
  AT_CMD_ATpCPBR,
  AT_CMD_ATpCPBW,

  // SMS
  AT_CMD_ATpCSMS,
  AT_CMD_ATpCMGF,
  AT_CMD_ATpCMGS,

  // Packet
  AT_CMD_ATpCGDCONT,

  _AT_CMD_COUNT,
};

