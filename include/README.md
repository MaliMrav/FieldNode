# Project headers

Project-wide headers and interfaces belong here. Prefer narrow interfaces that
allow application code to use a driver without depending on its register-level
implementation.

Keep board-specific pin assignments in the platform/board layer. Sensor
configuration and protocol definitions should not be mixed into a global
hardware header.
