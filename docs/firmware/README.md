# Firmware architecture

FieldNode firmware is an independent PlatformIO project written in C and built
against libopencm3.

## Initial principles

- Bare-metal firmware; no Arduino framework and no RTOS in the initial design.
- Keep hardware-specific code in the STM32L0 platform layer.
- Keep peripheral drivers independent of application scheduling.
- Let services coordinate sensor, power and telemetry operations.
- Make sleep entry and wake-up sequencing explicit.
- Keep radio framing separate from sensor representation.
- Avoid dynamic allocation unless the benefit is clear and memory use is bounded.

## Planned modules

| Module | Responsibility |
|---|---|
| Platform / STM32L0 | Clock, GPIO, RTC, ADC, sleep and interrupt setup |
| Radio / RFM69CW | Radio registers, FIFO, IRQ and low-level transmit/receive |
| Protocol | Addressing, framing, CRC, ACK/retry and payload encoding |
| Sensor drivers | Device-specific measurement and shutdown |
| Sensor manager | Select, initialise and sample configured sensors |
| Power manager | Sensor power domains and battery monitoring |
| Telemetry service | Assemble measurements into protocol payloads |
| Application | Sampling cadence and wake-cycle state machine |

The module boundaries will be refined as actual drivers are ported. Do not add
interfaces solely to anticipate hypothetical future hardware.

## AAduino Zero lineage

Kanflo's RFM69CW driver and RF link layer are the initial reference. Porting is
to be incremental: establish a known-good PlatformIO build, compare behaviour
with upstream, then introduce FieldNode-specific changes behind tests.

See the [root-level third-party notices](https://github.com/MaliMrav/fieldnode/blob/main/THIRD_PARTY_NOTICES.md)
and the [radio protocol notes](../protocol/README.md).
