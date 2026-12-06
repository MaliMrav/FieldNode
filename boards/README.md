# PlatformIO board definitions

This directory contains FieldNode-specific board definitions.

## fieldnode_stm32l052

The initial definition targets the STM32L052 x6 memory class:

- Cortex-M0+
- 32KB Flash
- 8KB SRAM
- 32MHz maximum core clock

The current MCU identifier, `stm32l052t6t6`, is a **provisional 36-pin LQFP
ordering-code choice** used to initialise the PlatformIO target. It is not yet
a frozen PCB component selection. Confirm the exact orderable device, package,
pinout and temperature grade against the final schematic and current ST
documentation before ordering components.

The default libopencm3 linker-script generation currently treats the full
Flash region as application space. The AAduino-derived bootloader arrangement
and application offset have not yet been ported. Uploading to a physical board
must wait until the final memory map and boot procedure are documented.
