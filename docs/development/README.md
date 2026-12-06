# Development environment

FieldNode uses PlatformIO with the ST STM32 platform and libopencm3.

## Prerequisites

- Git.
- Python 3 and PlatformIO Core, or the PlatformIO IDE extension for VS Code.
- An ARM GNU toolchain and debug probe, installed automatically or configured
  through PlatformIO.
- An ST-Link compatible SWD probe for target programming/debugging.

## Configure and build

From the repository root:

```sh
pio project config
pio run
```

The initial target is a toolchain/build scaffold. A successful build does not
mean the firmware is ready to deploy: the bootloader region, application start
address, final MCU package, pin assignments and radio configuration still need
hardware validation.

## Upload and debug

The configuration selects ST-Link for upload and debugging. Do not use
`pio run -t upload` until a compatible target board is connected and the
memory layout has been checked against the actual hardware.

## Local configuration

Machine-specific overrides may be added to `platformio.local.ini`. That file
is ignored by Git and must not contain values that should be shared by the
project. Keep secrets and device-specific settings out of committed source.

## Documentation site

Install the optional documentation dependencies and build the MkDocs site:

```sh
python -m pip install -r requirements-docs.txt
mkdocs build --strict
```

## Validation expectations

As firmware is added, CI should validate PlatformIO builds for each supported
environment, host-side unit tests for portable logic, documentation builds,
and formatting/static-analysis checks where useful.

Power measurements and RF interoperability are hardware tests and must be
recorded separately from a successful compiler run.
