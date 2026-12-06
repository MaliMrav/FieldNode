# Hardware design

FieldNode hardware source will live in this directory. Schematics, PCB source,
manufacturing outputs, component libraries and bills of materials should be
kept under version control where practical.

## Initial power architecture

```text
5V USB-C input
    |
    v
BQ25185 charger / power path <----> 1S Li-ion / LiPo
    |
   SYS
    |
    v
TPS63900 buck-boost
    |
    +---- 3V3_ALWAYS
    |
    +---- switched sensor rail
```

The BQ25185 is the selected charger/power-path device. The TPS63900 is the
selected 3.3V buck-boost regulator. This is an architectural baseline, not a
completed schematic.

## Hardware questions still open

- Exact STM32L052 order code and package.
- RFM69CW frequency variant, RF matching and antenna implementation.
- USB-C receptacle, CC resistors, ESD and input protection.
- Battery connector, cell chemistry/charge specification, NTC and protection.
- BQ25185 charge current, input current limit and thermal design.
- TPS63900 configuration, peak load margin and transient response.
- Always-on versus switched sensor power domains.
- Sensor connector pinout, bus pull-ups and back-power prevention.
- External NTC and PT1000 excitation/measurement front-end.
- Flash device and bootloader/application Flash allocation.
- PCB thermal separation for ambient sensors.

No board should be manufactured from the architecture notes alone. Component
datasheets, footprints, pin muxing, absolute maximum ratings and layout
recommendations must be checked in the schematic and PCB review.
