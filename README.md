[![pre-commit.ci status](https://results.pre-commit.ci/badge/github/espressif/esp-flasher-stub/master.svg)](https://results.pre-commit.ci/latest/github/espressif/esp-flasher-stub/master)

# ESP Flasher Stub

ESP Flasher Stub is a set of small firmware programs (stubs) that run on Espressif ESP chips to enable fast and reliable flash programming via [esptool](https://github.com/espressif/esptool/) and [esp-serial-flasher](https://github.com/espressif/esp-serial-flasher). When esptool connects to an ESP chip, it uploads the flasher stub into the chip's RAM. The stub then takes over communication, providing faster flash operations and additional features compared to the chip's built-in ROM bootloader.

This project has replaced the deprecated [legacy flasher stub of esptool](https://github.com/espressif/esptool-legacy-flasher-stub/) and is the default flasher stub since esptool [v5.3](https://github.com/espressif/esptool/releases/tag/v5.3.0).

## Documentation

- [Architecture](docs/architecture.md) - Firmware architecture, source code structure, modules, and build system internals
- [Development Guide](docs/development-guide.md) - Reporting issues, development setup, testing, CI/CD, and release process
- [Plugin System](docs/plugin-system.md) - Runtime-loadable plugin architecture and guide for adding new plugins
- [NAND Flash Support](docs/plugins/nand-flash.md) - NAND flash programming support (preview)
- [SPI Transport](docs/plugins/spi-transport.md) - SPI slave transport plugin for esp-serial-flasher
- [SDIO Transport](docs/plugins/sdio-transport.md) - SDIO transport plugin

## Supported Chips

| Architecture | Chips |
|---|---|
| Xtensa | ESP32, ESP32-S2, ESP32-S3 |
| RISC-V | ESP32-C2, ESP32-C3, ESP32-C5, ESP32-C6, ESP32-C61, ESP32-H2, ESP32-H21, ESP32-H4, ESP32-P4, ESP32-P4 (rev1), ESP32-S31 |
| Xtensa (LX106) | ESP8266 |

## Obtaining Pre-built Stub JSON Files

The pre-built regular stub JSON files are available from two sources:

- **GitHub Releases** – Download the JSON files for all supported chips from the [releases page](https://github.com/espressif/esp-flasher-stub/releases).
- **npm** – Install the [`esp-flasher-stub`](https://www.npmjs.com/package/esp-flasher-stub) package for use in JavaScript/TypeScript projects.

## Build Dependencies

### Submodules

The project depends on [esp-stub-lib](https://github.com/espressif/esp-stub-lib/) as a git submodule. Make sure to initialize it before building:

```sh
git submodule update --init --recursive
```

### Toolchains

The following toolchains must be set up and available in your PATH:
1. [`xtensa-lx106-elf-*`](https://docs.espressif.com/projects/esp8266-rtos-sdk/en/latest/get-started/index.html#setup-toolchain)
2. [`xtensa-*-elf-*`](https://github.com/espressif/crosstool-NG)
3. [`riscv32-esp-elf-*`](https://github.com/espressif/crosstool-NG)

There is a convenience script for AMD64 Linux machines to download and install them into the `toolchains` directory:
```sh
mkdir -p toolchains
cd toolchains
../tools/setup_toolchains.sh
```

Then source the export script in every terminal where the project is used:
```sh
. ./tools/export_toolchains.sh
```

### Python Dependencies

[pyelftools](https://github.com/eliben/pyelftools) is needed for ELF file analysis. Install it in a virtual environment:

```sh
python -m venv venv
source venv/bin/activate
pip install pyelftools
```

Activate the virtual environment in every terminal where the project is used:
```sh
source venv/bin/activate
```

> [!NOTE]
> **Target tests only:** Running or building the target tests in `unittests/target/` additionally
> requires [esptool](https://github.com/espressif/esptool/) (`pip install esptool`). It is used
> to convert compiled ELF files to loadable binaries (`elf2image`) and to upload them to hardware
> (`load_ram`). Host tests (`unittests/host/`) have no esptool dependency.

## How to Build

### Build for One Selected Chip Target

```sh
mkdir -p build
cmake . -B build -G Ninja -DTARGET_CHIP=esp32s2   # Replace with your desired chip, e.g. esp32, esp8266
ninja -C build
```

### Build for All Supported Chip Targets

```sh
./tools/build_all_chips.sh
```

### SPI Transport

The SPI transport lets [esp-serial-flasher](https://github.com/espressif/esp-serial-flasher) talk to the stub over the SPI download interface. It is a [transport plugin](docs/plugins/spi-transport.md), so the stub carries its code only when the host loads it. The regular build embeds it in `<target>.json` for every chip that supports it; no build option is needed.

### SDIO Transport

The SDIO transport lets a host talk to the stub over the SDIO download interface. Like SPI, it is a [transport plugin](docs/plugins/sdio-transport.md) that the regular build embeds in `<target>.json` for every chip that supports it.

## How to Use with Esptool

1. Install the latest esptool from the `master` branch as described in [Testing the Latest Code](https://docs.espressif.com/projects/esptool/en/latest/esp32/contributing.html#testing-the-latest-code).
2. Obtain the flasher stub binaries as JSON files either from the [releases page](https://github.com/espressif/esp-flasher-stub/releases) or from the artifacts of a [Build and release](https://github.com/espressif/esp-flasher-stub/actions/workflows/build_and_release.yml) workflow run.
3. Replace the esptool JSON files in the `esptool/targets/stub_flasher` directory with the obtained JSON files.

    Example copy command (adjust the path to your esptool directory):

    ```sh
    cp build-*/*.json ~/esptool/esptool/targets/stub_flasher/2/
    ```

## How It Works

The flasher stub operates through upload, initialization, handshake (`OHAI` over the selected transport), and a command loop that handles flash, memory, register, and SPI operations. UART and USB transports use SLIP framing; SDIO and SPI use raw command frames. For details, see the [Architecture](docs/architecture.md) document.

## Contributing

We do not accept pull requests. We value issues that explain a bug well, or that define a feature clearly and explain why it should be added. Read the [Contributing](docs/development-guide.md#contributing) section of the Development Guide before you open an issue.

## How to Release (for Maintainers Only)

See the [Releasing](docs/development-guide.md#releasing-maintainers-only) section of the Development Guide.

## License

This document and the attached source code are released as Free Software under either the [Apache License Version 2](LICENSE-APACHE) or [MIT License](LICENSE-MIT) at your option.
