## v2.2.0 (2026-12-16)

### ✨ New Features

- **esp32c2,esp32c3**: enable clock boost on UART and bump esp-stub-lib *(Jaroslav Burian - fdd0724)*


## v2.1.1 (2026-12-15)

### 🐛 Bug Fixes

- **esp32s31**: disable watchdogs on USB *(Vojtech Piroch - a4dbe99)*
- **transport**: disable watchdogs on USB-OTG *(Jaroslav Burian - 222f83d)*


## v2.1.0 (2026-12-09)

### ✨ New Features

- Support SPI for esp32h2 and esp32h21 and fix USB-OTG transmit *(Vojtech Piroch - f196f43)*

### 🐛 Bug Fixes

- **flash**: scale 4-byte ready wait to block erase time *(Vojtech Piroch - d55a6fe)*

### 📖 Documentation

- Mention the chips of each plugin only once *(Vojtech Piroch - a2d6123)*


## v2.0.0 (2026-11-13)

### 🚨 Breaking changes

- The stub talks over SDIO only if the host loads the sdio
plugin. Hosts that upload only the base stub can no longer use SDIO. *(Vojtech Piroch - 2d3df4e)*
- esptool loads NAND only after it writes the plugin entry
into plugin_start[] at plugin_start_offset. esptool releases that patch
the FPT refuse to load NAND with this stub. *(Jaroslav Burian - 5b20a18)*

### ✨ New Features

- **sdio**: Move SDIO transport into plugin *(Vojtech Piroch - 2d3df4e)*
- **plugin**: Let the base stub start plugins at boot *(Jaroslav Burian - 5b20a18)*
- **plugin**: Add support for transport plugins *(Vojtech Piroch - dff8896)*
- Bump esp-stub-lib for ESP32-C61 SDIO support *(Vojtech Piroch - 23177e7)*


## v1.5.0 (2026-11-04)

### ✨ New Features

- **spi**: Add support for SPI transport *(Vojtech Piroch - 386dbe7)*

### 🔧 Code Refactoring

- **plugin**: link esp-stub-lib into plugins *(Jaroslav Burian - 3a0fc02)*


## v1.4.1 (2026-10-14)

### 🐛 Bug Fixes

- Update stub - ESP32-C61 ECO5, ESP32-P4 ECO8 and ESP32-C5 160MHz PLL *(Peter Dragun - bda1df4)*

## v1.4.0 (2026-10-07)

### ✨ New Features

- **esp32c6**: enable clock boost on UART and bump esp-stub-lib *(Jaroslav Burian - c775281)*

### 🐛 Bug Fixes

- **esp32c5**: bump esp-stub-lib for ECO4 and ECO5 opiflash support *(Jaroslav Burian - a300b0e)*

### 📖 Documentation

- **contributing**: Rewrite the contribution guide and add AGENTS.md *(Roland Dobai - e6ff519)*


## v1.3.0 (2026-09-17)

### ✨ New Features

- **esp32h21**: add flasher stub support *(Jaroslav Burian - db2b8ff)*
- enable UART clock boost for ESP32-S3 and ESP32-H4 *(Jaroslav Burian - 448a89c)*

### 🐛 Bug Fixes

- **esp32c61**: stop the iram window from overlapping dram *(Jaroslav Burian - cb6578c)*


## v1.2.2 (2026-08-19)

### 🐛 Bug Fixes

- **esp32p4**: bump esp-stub-lib to skip ROM flash XPD when PMU latch is set *(Jaroslav Burian - 11672eb)*


## v1.2.1 (2026-08-07)

### 🐛 Bug Fixes

- **esp32s31**: bump esp-stub-lib for 4-byte addressing *(Jaroslav Burian - 33c03dd)*


## v1.2.0 (2026-08-07)

### ✨ New Features

- **esp32s31**: enable flasher stub support *(Jaroslav Burian - 1aaebc8)*


## v1.1.0 (2026-07-23)

### ✨ New Features

- **esp8266**: enable LTO for flasher stub *(vvzvlad - 4812f15)*
- enable UART clock boost on safe chips *(vvzvlad - b2e91aa)*
- skip erase on already-blank sectors *(vvzvlad - 79e0ef3)*
- add GitHub workflow for publishing npm package *(Liu Ruichao - e1afc10)*

### 🐛 Bug Fixes

- **esp32**: bump esp-stub-lib for HSPI strap flash attach *(Jaroslav Burian - 432eb8a)*
- **esp32p4**: bump esp-stub-lib for CPLL root mux select *(Jaroslav Burian - 4000d5a)*
- **flash**: preserve eFuse SPI pad attach *(Jaroslav Burian - e322dc3)*

### 🔧 Code Refactoring

- compute plugin load addresses at build time *(Frantisek Hrbata - 19e753f)*


## v1.0.0 (2026-06-05)


## v0.8.1 (2026-05-29)

### 🐛 Bug Fixes

- **flash**: remove faulty guard in flash_defl_data handler *(Jaroslav Burian - 4a31133)*


## v0.8.0 (2026-05-28)

### ✨ New Features

- **uart**: Add RX FIFO threshold and timeout *(Vojtech Piroch - 6b6578f)*
- add SDIO transport support *(Jaroslav Burian - dcd6558)*

### 🐛 Bug Fixes

- scope ESP8266 miniz data sections *(Jaroslav Burian - e175f64)*

### 🔧 Code Refactoring

- separate receive buffering from transports *(Jaroslav Burian - ece9980)*


## v0.7.0 (2026-05-04)

### ✨ New Features

- **esp32s31**: Add USB-Serial/JTAG support *(Radim Karniš - 1d28e9c)*

### 🐛 Bug Fixes

- **init**: Prevent Guru Meditation error sduring clock initialization *(Radim Karniš - 76dbab8)*
- **flash**: pass null flash state in stub main *(Jaroslav Burian - d459c62)*


## v0.6.0 (2026-04-17)

### ✨ New Features

- **esp32s31**: Implement support for the ESP32-S31 target *(Radim Karniš - 1d7331a)*
- **esp32s3**: Add NAND flash chip support via the new plugin system *(Roland Dobai - 830118e)*


## v0.5.1 (2026-03-31)

### 🐛 Bug Fixes

- **esp32-p4**: Fix ECO7 early guru meditation errors during boot up *(Radim Karniš - 3f56de2)*


## v0.5.0 (2026-03-25)

### ✨ New Features

- **esp32-p4**: Support ECO7 (rev3.2) *(Radim Karniš - c8a372d)*

### 🔧 Code Refactoring

- remove esptool build dependency, use pyelftools directly *(Roland Dobai - 371cc6c)*


## v0.4.0 (2026-03-24)

### ✨ New Features

- add plugin support for loading optional features on request *(Roland Dobai - 966ce00)*


## v0.3.0 (2026-03-19)

### ✨ New Features

- **esp32c61**: Add large flash support *(Jaroslav Burian - 0cece56)*

### 📖 Documentation

- add initial documentation structure *(Roland Dobai - bc0066d)*


## v0.2.0 (2026-02-16)

### ✨ New Features

- **esp32-h4**: Support the ESP32-H4 target *(Radim Karniš - 7f8902e)*
- **commands**: Flash data after successful response is sent to increase throughput *(Jaroslav Burian - 9c57067)*
- **commands**: Start async erase while waiting for new data for flashing *(Jaroslav Burian - 2a17a6f)*
- **commands**: Calculate checksum of data to be flashed *(Jaroslav Burian - e2c4115)*
- **slip**: Add double buffering for data reception to improve throughput *(Jaroslav Burian - a4bb702)*
- **esp32p4**: Add a separate >=ECO5 target *(Radim Karniš - c0d3927)*
- **commands**: Add compressed flashing support *(Jaroslav Burian - 962d319)*
- **commands**: Add change baudrate support *(Jaroslav Burian - 3681f7d)*
- **commands**: Add flash reading support *(Jaroslav Burian - e33ba64)*
- **commands**: Add MD5 check support *(Jaroslav Burian - 1b4664a)*
- **usb-otg**: Add support for USB-OTG RX/TX *(Radim Karniš - 4114166)*
- **transport**: Add USB-Serial/JTAG and transport layer selection support *(Radim Karniš - fa785ba)*
- **slip**: Implement SLIP protocol and OHAI handshake *(Radim Karniš - a7c5c1b)*
- Update esp-stub-lib to incorporate latest features and fixes *(Jaroslav Burian - e4e025e)*
- Increase CPU frequency to speed up operations *(Jaroslav Burian - 8ef3138)*
- Disable watchdogs when USB-Serial-JTAG is used *(Jaroslav Burian - 0af8d1a)*
- Add basic flash support *(Jaroslav Burian - 281eb39)*
- Implement basic commands *(Jaroslav Safka - 2bdb7ec)*
- Add UART support for slip frame receive *(Jaroslav Burian - ae5f342)*
- Add slip functions for receive *(Jaroslav Burian - 7ca57aa)*
- add tools/install_all_chips.sh *(Jaroslav Safka - 7674d6b)*
- Add support for basic commands *(Jaroslav Burian - d2b4e94)*
- Add command handling loop *(Jaroslav Burian - 45e76a4)*

### 🐛 Bug Fixes

- **transport**: Flush USB-Serial/JTAG after each frame *(Jaroslav Burian - 6994b74)*
- **slip**: Allow reception into second buffer even if first buffer is complete *(Jaroslav Burian - 9e591da)*
- **slip**: Add volatile to variables called from interrupt to avoid sync issues *(Jaroslav Burian - c9822bb)*
- **commands**: Wait for erase completion before responding to ERASE_REGION command *(Jaroslav Burian - 4fcd6f7)*
- **commands**: Avoid reading issues of esptool by setting max_unacked_packets to 1 *(Jaroslav Burian - 84c48af)*
- **commands**: Do not expect second parameter of SPI_ATTACH command *(Jaroslav Burian - c3865d7)*
- **commands**: Do not include Adler-32 checksum in flash data remaining calculation *(Jaroslav Burian - 11d177c)*
- **usb-otg**: Handle chip resets triggered via RTS line *(Radim Karniš - 4028ada)*
- **commands**: Hard-code max in-flight packets to 2 for read flash command *(Jaroslav Burian - d01f11d)*
- **flash**: Allow erase over ROMs default flash size *(Jaroslav Burian - 5eb4c4f)*
- **commands**: Interpret correctly execute flag for MEM_END command *(Jaroslav Burian - 37bc574)*
- **load_ram**: Fix wrong MEM cmd opcodes *(Radim Karniš - af3dba6)*
- Erase bss section at the beginning *(Jaroslav Burian - e841b3f)*
- Account for checksum field in command header *(Jaroslav Burian - 8deb40c)*
- sending error responses (align with esptool) *(Jaroslav Safka - 0f45388)*
- make build_all_chips.sh current path independent *(Jaroslav Safka - 5a93b1a)*
- Use compiler flags globally so it applies to esp-stub-lib *(Jaroslav Burian - 86271db)*
- Reorder CMakeLists.txt to fix builds on MacOS *(Radim Karniš - eeb13e5)*

### 🔧 Code Refactoring

- **commands**: Remove code repetition and improve readability in command_handler *(Jaroslav Burian - cbd377e)*
- **commands**: Separate RAM and Flash flashing states to save RAM usage *(Jaroslav Burian - e089646)*
- **ld**: Reduce code duplication by defining common ld *(Radim Karniš - 3a0126a)*
- Use int for return values and typedefs for enums and structs *(Jaroslav Burian - d7967a1)*
- Use common place for build flags in CMakeLists *(Jaroslav Burian - f29923d)*


## v0.1.0 (2025-05-13)

### ✨ New Features

- add missing chip targets *(Roland Dobai - 9403482)*
- Produce JSON outputs from ELF binaries *(Roland Dobai - d4bc777)*
- Build with the esp-stub-lib *(Roland Dobai - baea82b)*
- Adopt cmake for project build system generation *(Roland Dobai - a812780)*
- add esp-stub-lib dependency *(Roland Dobai - 5fdad64)*
