# Contributing to FieldNode

FieldNode is being developed as an open engineering project. Contributions,
questions and technical discussion are welcome.

## Before changing the design

- Read the project README, architecture notes and relevant hardware or firmware
  documentation.
- Check Architectural history before changing an established design decision.
- Explain the requirement and the trade-off behind a proposed change.

## Firmware conventions

- Keep the initial firmware in C and use the libopencm3 interfaces selected by
  the project.
- Keep hardware-specific implementation in the STM32 platform layer.
- Keep sensor and radio drivers separate from application policy.
- Avoid dynamic allocation unless there is a clear resource and lifetime reason.
- Make sleep, wake-up and peripheral power-state transitions explicit.
- Do not add Arduino, an RTOS or network/MQTT dependencies without an
  architectural decision.

## Power and measurement changes

Where practical, include measurements for sleep, sensor acquisition and radio
transmission. Record the test conditions, battery voltage, sensor configuration
and measuring instrument. Do not present component datasheet values as measured
whole-board performance.

## Third-party code

Preserve copyright and licence headers when importing or adapting source.
Update THIRD_PARTY_NOTICES.md and identify modifications. Do not remove upstream
attribution.

## Changes

Prefer focused commits with descriptive messages. Update documentation and
CHANGELOG.md when a change alters project behaviour, architecture or supported
hardware.
