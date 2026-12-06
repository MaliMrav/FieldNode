# Hardware architecture

This page records the current hardware direction and outstanding decisions.

## Power chain

The selected architecture is:

1. 5V USB-C input.
2. TI BQ25185 single-cell charger and power-path manager.
3. One-cell Li-ion/LiPo battery.
4. TI TPS63900 buck-boost regulator.
5. Regulated 3.3V core supply, with a separately controlled sensor supply.

The BQ25185 SYS output feeds the TPS63900. The TPS63900 must be configured and
validated for the complete peak load, including radio transmit current and any
sensor warm-up or measurement pulses.

The charger is not a substitute for verifying the cell's permitted charge
voltage/current, temperature range and protection requirements. The salvaged
cell must be positively identified and tested before being used in a deployed
node.

## Core electronics

- STM32L052 x6 memory class (32KB Flash / 8KB SRAM).
- RFM69CW, with frequency variant and antenna to be selected for the deployment
  region.
- 32.768kHz RTC crystal.
- SWD debug/programming interface.
- UART access for diagnostics.
- Optional SPI flash, conditional on the memory and energy budget.

## Environmental sensing

The initial reference configuration is BME280. SHT4x is a possible alternative
for temperature/humidity where its accuracy and interface characteristics are
preferred.

For ambient temperature, device self-heating is not the only concern. Heat
conducted from the MCU, radio, charger and regulator can bias measurements.
Sensor placement, a thermally isolated PCB extension or a remote sensor head
should be considered.

## External passive temperature

A switched, low-current measurement front-end can support a 10k NTC thermistor.
PT1000 support may require a more carefully designed excitation/reference and
analogue front-end. Measurement current must be low enough to avoid probe
self-heating, and excitation should be disabled between measurements where
practical.

## Optional air-quality modules

VOC, NDIR CO2 and particulate sensors have very different power and thermal
profiles. Treat them as optional modules; do not assume they can all operate
from the same low-power switched 3.3V rail. Some modules may require a separate
voltage rail, high peak current or long warm-up time.

## Physical layout

A useful initial PCB floorplan separates power and charging, MCU/radio/debug
circuitry and ambient environmental sensing. Keep ambient sensors away from
heat sources and give them access to ambient air. The antenna keep-out and RF
layout must follow the selected radio module and antenna requirements.

## Design status

No schematic or PCB has yet been approved. This document is a design brief;
datasheet checks, component selection, pin mapping, layout and measurements
remain part of the engineering work.
