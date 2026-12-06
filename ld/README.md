# Linker and memory layout

The initial PlatformIO/libopencm3 configuration generates its linker script
from the selected MCU definition. This is sufficient for the early build
scaffold, but it is not yet the final FieldNode memory layout.

Before firmware is deployed, this directory will contain the reviewed
application/bootloader linker script(s). The design must account for:

- the STM32L052 Flash and SRAM capacities;
- the bootloader region and application start address;
- any persistent configuration / EEPROM-emulation area;
- bootloader communication memory, if required;
- interrupt-vector relocation and update/recovery behaviour.

AAduino Zero reserves an 8KB bootloader region in its application linker
script, but that value must be revalidated against the bootloader code selected
for FieldNode rather than copied without review.
