# Architectural history

This document records the significant architectural choices and their reasoning.
It complements the more detailed notes in [docs/](docs/README.md).

## 2026-12-06 — Project foundation

### 001. FieldNode is an independent project

FieldNode has its own repository, source tree, PlatformIO configuration, hardware
designs and development history. It is not a clone or fork of AAduino Zero.

**Reason:** retain the ability to evolve the board and firmware around the FieldNode
requirements while acknowledging and selectively reusing proven upstream work.

### 002. PlatformIO with libopencm3

The firmware is a bare-metal C project using PlatformIO's ST STM32 platform and
libopencm3. Arduino and an RTOS are not part of the initial architecture.

**Reason:** retain direct control over peripheral setup, sleep states, timing and
power while benefiting from a reproducible project build system.

### 003. Sensor node and gateway are separate systems

FieldNode measures, packages and transmits sensor data over the RFM69CW link.
FieldGateway will receive and decode those frames and publish them to MQTT.

**Reason:** the battery-operated node should not need Wi-Fi, MQTT or Home Assistant
functionality. The gateway owns the network-facing integration.

### 004. Initial power architecture

The initial direction is 5V USB-C input, BQ25185 charger/power-path management,
one-cell Li-ion/LiPo battery and TPS63900 buck-boost conversion to 3.3V.

The 3.3V design distinguishes an always-on core rail from a switchable sensor
supply. Exact circuit implementation, battery protection, charge current and
thermal behaviour remain subject to datasheet review and measurement.

### 005. AAduino Zero is the radio and low-power reference

Johan Kanflo's AAduino Zero is the initial reference for STM32L052/RFM69CW
operation, the RF link layer, acknowledgements/retries and low-power sequencing.

**Reason:** preserve proven behaviour where it is useful rather than changing the
radio protocol or MCU architecture prematurely. Imported code will retain its
original MIT notices and be documented in THIRD_PARTY_NOTICES.md.

### 006. Sensor composition is configurable

The core is intended to support a base environmental sensor, external passive
temperature probes and optional higher-power air-quality modules.

**Reason:** not every deployment needs every sensor. Heated gas sensors, NDIR
sources or fans require separate power, duty-cycle and thermal budgets.

## Status of decisions

The above records establish the project's direction, not a claim that the
schematic or firmware has been validated. Hardware-specific details remain open
until the exact MCU order code, radio variant, bootloader layout and sensor
connectors are selected.
