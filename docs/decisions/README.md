# Architecture decision records

Significant design choices are recorded in the repository's
[architectural history](https://github.com/MaliMrav/fieldnode/blob/main/ARCHITECTURAL_HISTORY.md).
Focused records will be added here when a decision needs a fuller statement of
context, options, consequences and reconsideration criteria.

Current decisions and design directions:

- Independent repository and PlatformIO/libopencm3 firmware.
- Sensor-node and gateway separation.
- AAduino Zero as the initial radio/low-power reference.
- BQ25185 + 1S Li-ion/LiPo + TPS63900 power direction.
- Configurable sensor composition and separate higher-power sensor modules.

All hardware-specific values remain subject to schematic review and measurement.
