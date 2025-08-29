# GSM - AT Command parser and executor

### Commands implemented:
- [partially] AT+QENG
- [partially] AT+QNWINFO
- [partially] AT+COPS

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

### TODO:
- [x] Handle parsing of optional fields.
- [ ] Handle parsing of list type fields.
- [ ] Implement all AT commands required for the task.
- [ ] SMS functionality
- [ ] Implement command variant handling for different modems.
- [ ] Improve error handling and memory management.
- [ ] Improve parser debugging infrastructure.
- [ ] Improve project build process.

