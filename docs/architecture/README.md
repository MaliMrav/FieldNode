# System architecture

FieldNode is a wireless sensor node, not a complete IoT gateway. Its job is to
acquire configured measurements, construct a radio frame, deliver it to a
gateway and return to a low-power state.

## Logical composition

```mermaid
flowchart TB
    USB[5V USB-C] --> CHG[BQ25185 charger and power path]
    BAT[1S Li-ion / LiPo] <--> CHG
    CHG --> SYS[SYS]
    SYS --> REG[TPS63900]
    REG --> CORE[3.3V core rail]
    CORE --> MCU[STM32L052]
    CORE --> RF[RFM69CW]
    CORE --> RTC[32.768kHz RTC]
    CORE --> SENSOR_SW[Sensor load switch]
    SENSOR_SW --> SENSORS[Configurable sensor modules]
    MCU <-->|SPI| RF
    MCU <-->|I2C / SPI / ADC / GPIO| SENSORS
    RF --> GW[FieldGateway]
    GW --> MQTT[MQTT / Home Assistant]
```

The diagram is logical. Actual power-domain boundaries, signal routing and
connector pinout will be finalised in the schematic.

## Architectural layers

### Hardware platform

Owns MCU clocking, pin assignments, interrupt routing, RTC operation, ADC
configuration and low-power state transitions. The initial platform is the
STM32L052.

### Device drivers

Own the register-level operation of a specific device: RFM69CW, BME280, SHT4x,
external ADC/front-end or SPI flash. Drivers should not decide when the whole
node transmits or sleeps.

### Services

Coordinate sensor acquisition, switched sensor power, battery measurement,
telemetry encoding and radio access.

### Application

Owns the sampling schedule and high-level state machine. It decides which
configured capabilities run during a wake cycle.

### Radio protocol boundary

Carries node identity, frame metadata and measurement payloads between
FieldNode and FieldGateway. It is independent of MQTT and Home Assistant.

## Wake cycle

A normal measurement cycle is expected to:

1. Wake from an RTC or other configured event.
2. Read configuration and determine which sensors are enabled.
3. Enable only the required sensor power domains.
4. Wait for sensor-specific readiness / settling time.
5. Acquire measurements and battery state.
6. Assemble and transmit the telemetry frame.
7. Apply the selected acknowledgement / retry policy.
8. Power down optional sensors and peripherals.
9. Return to the selected low-power state.

This is an intended workflow, not implemented firmware yet.

## Power domains

The initial design distinguishes:

- **3V3_ALWAYS:** MCU, RFM69CW and only those components required to remain
  available during node sleep.
- **3V3_SENSOR:** a controlled supply for optional or higher-power sensor
  modules.

Interfaces must be designed to avoid back-powering a sensor through I²C, SPI,
UART or GPIO when its supply is switched off. Pull-ups, pin states and isolation
must be reviewed as part of the circuit design.

## Modularity

Sensor selection is a build-time and/or configuration-time composition
question. The core should not carry the consumption of every sensor module.
The common sensor interface will be defined when the first drivers are
implemented, based on real device requirements rather than speculative
abstraction.

## Explicit non-goals

The sensor node does not host MQTT client or broker functionality, Wi-Fi or
Ethernet networking, Home Assistant integration, gateway routing or data
persistence services. Those responsibilities belong to FieldGateway or
higher-level infrastructure.
