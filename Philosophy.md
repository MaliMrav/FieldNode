# FieldNode philosophy

FieldNode is an engineering project about making useful measurements with a
small energy budget.

The firmware is only one part of the system. The battery, power path, PCB layout,
sensor physics, antenna, radio protocol and gateway all influence the quality
of the result.

## Measure the system, not just the components

A datasheet current figure is a starting point, not a system power budget.
Sleep current must be measured on the assembled board. Sensor warm-up, radio
transmission, retries, regulator losses, leakage and battery condition must be
included in the energy model.

## Preserve measurement integrity

A temperature sensor measures the temperature of its sensing element. PCB heat,
charger dissipation, regulator losses and sensor self-heating can all bias an
ambient reading. Physical placement, thermal isolation and external probes are
part of the measurement design.

## Keep the node small in responsibility

The node senses, timestamps, packages and transmits. It does not need to know
about MQTT topics, Wi-Fi credentials or Home Assistant entities. Those belong
at the gateway and integration layers.

## Make composition explicit

A simple temperature node and an air-quality node should share a common core
without carrying the power consumption or complexity of every possible sensor.
Capabilities should be instantiated when required, not kept alive just in case.

## Prefer evidence over assumptions

Record measurements, test conditions, instrument limitations and conclusions.
When an assumption changes, update the design record. A measured trade-off is
more valuable than a precise-looking but unverified estimate.

## Explain why

Comments should explain intent and constraints. Architecture documents should
record the decisions that are difficult to infer from source code alone.
