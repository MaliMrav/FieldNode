# FieldNode

**A low-power, modular wireless sensor platform.**

FieldNode is an open hardware and firmware project for small, battery-operated environmental sensor nodes. The platform is being developed around an STM32L052 microcontroller and an RFM69CW sub-GHz radio, with configurable sensor interfaces and a deliberate focus on low energy consumption, measurement quality and understandable engineering.

The aim is to build a reusable sensor-node platform rather than a single-purpose weather sensor.

> **Project status:** Foundation and architecture in progress. The repository has been established; the first hardware revision, firmware port and RF interoperability tests have not yet been completed.

## Why FieldNode?

A good sensor node needs to do more than take a measurement and transmit a number. It must do so repeatably, with predictable energy consumption, reliable communications and a measurement path that does not unnecessarily influence the thing being measured.

FieldNode is guided by a few principles:

- **Measure deliberately.** Wake, acquire the measurements required, transmit, and return to a low-power state.
- **Treat energy as a design constraint.** Sleep current, sensor warm-up, radio airtime and battery condition all belong in the engineering budget.
- **Keep sensing modular.** The core should support different combinations of environmental, air-quality and external temperature sensors.
- **Protect measurement integrity.** Place sensitive ambient sensors away from heat-producing components; support remote passive probes where appropriate.
- **Separate responsibilities.** The node measures and transmits. A separate gateway receives the radio traffic and publishes it to MQTT.
- **Document the reasoning.** Record architectural decisions, assumptions, measurements and changes rather than documenting only the final implementation.

## Initial platform

The initial hardware direction is:

| Subsystem | Baseline |
|---|---|
| Main MCU | STM32L052, 32KB Flash / 8KB SRAM variant |
| Radio | HopeRF RFM69CW |
| Battery charger and power path | TI BQ25185 |
| Battery | One-cell Li-ion / LiPo |
| DC/DC conversion | TI TPS63900 buck-boost |
| Logic supply | Regulated 3.3V |
| Timekeeping | 32.768kHz low-frequency RTC crystal |
| Local storage | Optional 4Mbit SPI flash, subject to power and memory-layout review |
| Debug/programming | SWD and UART |

The intended power path is:

```text
5V USB-C
   |
   v
BQ25185 charger / power path <----> 1S Li-ion / LiPo
   |
  SYS
   |
   v
TPS63900 buck-boost
   |
   +---- 3V3_ALWAYS: MCU, radio and essential low-power circuitry
   |
   +---- switched sensor supply: optional sensor modules
```

The exact USB-C implementation, battery protection, charge-current setting, MCU package, bootloader partition and radio frequency variant remain hardware design items to be verified before a schematic is frozen.

## Sensor philosophy

The core board is intended to support a configurable mix of sensors rather than require every sensor on every node.

Potential sensor families include:

- **Environmental:** Bosch BME280 for temperature, relative humidity and pressure; Sensirion SHT4x family for temperature and humidity.
- **External passive temperature:** NTC thermistors and, where justified, PT1000 RTDs with a suitable measurement front-end.
- **Air quality:** VOC and CO₂ sensors such as SGP40 and SCD4x devices.
- **Future modules:** additional digital, analogue or externally powered sensors through a defined expansion interface.

Not every sensor is appropriate for a battery-operated node. Heated gas sensors, NDIR CO₂ sensors and fan-based particulate sensors can have substantially different current, warm-up and thermal requirements. They will be treated as optional modules with explicit power and measurement budgets.

For ambient temperature measurements, thermal layout matters as much as the sensor specification. The preferred arrangement is to place the sensing element away from the charger, regulator, MCU and radio, or use a remote sensor head / passive probe.

## Firmware and build system

FieldNode is an independent PlatformIO project using the ST STM32 platform and **libopencm3**. It is intended to remain a small, bare-metal C firmware project; Arduino and an RTOS are not part of the initial architecture.

The project will selectively reuse and adapt proven work from Johan Kanflo's [AAduino Zero](https://github.com/kanflo/aaduino-zero), particularly its RFM69 driver, RF link-layer mechanisms and low-power implementation. FieldNode will retain its own repository, board support, build configuration, firmware structure and development history.

The AAduino Zero protocol is the starting point for radio interoperability. Any changes or extensions will be documented and tested against the separate gateway implementation.

## FieldNode and FieldGateway

This repository contains the **sensor-node** hardware and firmware only.

The complementary **FieldGateway** project will be maintained separately. It will receive FieldNode radio packets, decode the agreed protocol and publish the measurements to MQTT for integration with systems such as Home Assistant.

The sensor node will not contain MQTT, Wi-Fi or Home Assistant dependencies.

## Repository layout

```text
FieldNode/
├── boards/             PlatformIO board definitions
├── docs/               Architecture, design decisions and engineering notes
├── hardware/            Schematics, PCB layouts, libraries and BOMs
├── include/             Project-wide interfaces and configuration
├── ld/                  Linker scripts and memory-layout definitions
├── src/                 Firmware source
├── test/                Host-side and target-side tests
├── platformio.ini       PlatformIO project configuration
├── VERSION              Project version
├── CHANGELOG.md         Notable project changes
└── THIRD_PARTY_NOTICES.md
```

The structure will evolve as implementation begins. Directories are separated by responsibility, not created merely to mirror another project.

## Getting started

The project foundation is being established. The PlatformIO target and board definition are provisional until the exact STM32L052 ordering code, bootloader memory map and initial hardware revision are confirmed.

Once the development environment is ready:

```sh
git clone https://github.com/MaliMrav/fieldnode.git
cd fieldnode
pio project config
pio run
```

See [Development](docs/development/README.md) for toolchain setup and the current build status.

## Design documentation

- [Architecture](docs/architecture/README.md)
- [Hardware](docs/hardware/README.md)
- [Firmware](docs/firmware/README.md)
- [Development](docs/development/README.md)
- [Architectural history](ARCHITECTURAL_HISTORY.md)
- [Project philosophy](Philosophy.md)
- [Third-party notices and acknowledgements](THIRD_PARTY_NOTICES.md)

## Acknowledgements

FieldNode builds on ideas and implementation experience from the open-source embedded community. In particular, we acknowledge **Johan Kanflo** and his [AAduino Zero](https://github.com/kanflo/aaduino-zero) project. Its low-power STM32L052/RFM69CW design and RF networking implementation provide an important reference for this work.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for licensing and source attribution details.

---

FieldNode is an engineering project. Hardware, firmware, radio configuration and battery operation must be validated before deployment. No production-ready or regulatory-compliant design is claimed at this stage.
