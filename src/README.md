# Firmware source

The firmware is organised by responsibility:

- `app/`: application state machine and sampling policy.
- `platform/stm32l0/`: STM32L0 clock, GPIO, RTC, ADC and low-power support.
- `drivers/`: device-level radio, sensor, flash and power-management drivers.
- `services/`: sensor orchestration, switched sensor power, battery monitoring
  and telemetry assembly.
- `protocol/`: packet encoding and the FieldNode/FieldGateway radio contract.

The initial `main.c` is a build scaffold only. Do not treat it as operational
sensor-node firmware.
