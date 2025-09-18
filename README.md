# GSM - AT Command executor and response parser

### Commands (partially) implemented:
- AT+QINISTAT
- AT+QSIMSTAT
- AT+QENG
- AT+QNWINFO
- AT+COPS
- AT+CNUM
- AT+CPBS
- AT+CMGF
- AT+CSMS
- AT+CMGS
- AT+CGDCONT

### Dependencies
- sigrok libserialport

### Build instructions (WIP)
#### Native
```
cmake --build build/
cmake -B build .
```
#### Cross compilation
Configure a toolchain.cmake file for your system (arm_toolchain.cmake can be used as an example).

You will also need to cross compile libserialport (see src/deps/install.sh)
```
cmake --toolchain arm_toolchain.cmake -B build .
cmake --build build/
```

### Objecvives
- [x] Read current operator.
- [x] Read connection status.
- [x] Read current band.
- [x] Read connected cell tower.
- [x] Read all available cell towers.
- [x] Read APN.
- [x] Read phone number.
- [x] Read MCC, MNC, CELL ID, LOCAL AREA CODE, PHYSICAL CELL ID.
- [x] Read current operator.
- [x] Read all available operators.
- [x] Send SMS messages.
- [ ] Pretty print results.
- [ ] Return APN via cli.
- [ ] Implement a command queue.
- [x] Support Quectel RG50x.


### TODO:
- [x] Improve command error handling.
- [x] Fix CNUM on RG50x.
- [ ] Parse all fields of GCDCONT on RG50x.
- [ ] Account for +CME ERRORS.
- [x] Fix COPS on RG50x.
- [x] Handle parsing of optional fields.
- [x] Handle parsing of list type fields.
- [ ] Improve command error handling.
- [ ] Fix at least 1 memory bug :P
- [ ] Improve parser debugging capabilities.
- [ ] Improve project build process.

