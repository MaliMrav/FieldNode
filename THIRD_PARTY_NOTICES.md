# Third-party notices and acknowledgements

FieldNode is an independent project. It acknowledges and selectively builds on
prior open-source work; it is not a fork of AAduino Zero.

## AAduino Zero — Johan Kanflo

- Project: https://github.com/kanflo/aaduino-zero
- Author: Johan Kanflo
- Upstream licence: MIT
- Upstream copyright: Copyright (c) 2017 Johan Kanflo
- Source: https://github.com/kanflo/aaduino-zero

AAduino Zero is the principal reference for the initial STM32L052/RFM69CW
platform, low-power operation and radio link-layer design. Its driver and
protocol code will be reviewed and selectively reused where appropriate.

**At this foundation commit, no AAduino Zero source files have been copied
into FieldNode.** When upstream source is imported or adapted, the original
copyright and licence header will be retained in the relevant files, and this
notice will be updated to identify the files and any modifications.

The MIT licence permits reuse and modification subject to its notice and
attribution conditions. FieldNode does not claim authorship of upstream code.

## libopencm3

- Project: https://github.com/libopencm3/libopencm3
- Licence: GNU Lesser General Public License, version 3 or later (LGPL-3.0-or-later)
- Usage: PlatformIO framework dependency for the STM32 bare-metal firmware.

libopencm3 is installed as a build dependency; its source is not copied into
this repository. Consult the upstream repository for its complete licence and
notices.

## PlatformIO

- Project: https://platformio.org/
- ST STM32 platform: https://github.com/platformio/platform-ststm32
- Usage: development environment, build orchestration and toolchain integration.

PlatformIO tooling is installed separately and is not redistributed as part of
FieldNode.

## Hardware component manufacturers

FieldNode documentation may refer to component names, specifications and
datasheets from Texas Instruments, STMicroelectronics, HopeRF, Bosch Sensortec,
Sensirion and other manufacturers. Their names and marks remain the property
of their respective owners. Such references do not imply endorsement.

---

This notice is a project-level summary, not a replacement for the complete
licence text shipped with any third-party component or source file.
