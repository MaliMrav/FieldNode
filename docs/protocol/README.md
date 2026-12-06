# Radio protocol and gateway boundary

FieldNode communicates with FieldGateway over the RFM69CW radio link. The
gateway is a separate project and is responsible for translating received
frames into MQTT messages.

## Starting point

The AAduino Zero RF link implementation is the reference for the initial
interoperability baseline. It includes node/network addressing and a
firmware-managed acknowledgement/retry scheme around the RFM69 driver.

FieldNode should preserve that behaviour initially, then make extensions only
when a concrete requirement exists.

## Protocol requirements

The protocol specification will define radio frequency, modulation, bitrate
and deviation; network identifier and node addressing; frame version and
message type; source/destination addressing; sequence numbers and duplicate
detection; payload encoding and measurement identifiers; CRC and
acknowledgement behaviour; encryption configuration and key provisioning;
retry limits, back-off and collision avoidance; and gateway behaviour when
frames are duplicated, delayed or lost.

## Compatibility

No FieldNode packet implementation has been ported or tested yet. Compatibility
with AAduino Zero and the future FieldGateway must be verified with captured
frames and two-way hardware tests.

## MQTT boundary

No MQTT topic naming, broker connection or Home Assistant entity logic belongs
in this repository. The protocol should describe measurements and node
metadata; FieldGateway owns downstream MQTT mapping.
