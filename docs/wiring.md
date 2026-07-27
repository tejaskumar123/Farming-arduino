# Wiring guide

Board: **NodeMCU 1.0 (ESP8266)**

## Pin map

| Component               | NodeMCU pin | Notes                                   |
|--------------------------|-------------|------------------------------------------|
| Soil moisture (analog)   | A0          | Only one analog pin on ESP8266           |
| DHT22 data                | D4          | Add a 10kΩ pull-up resistor between data and 3.3V if using a bare sensor (not needed for 3-pin breakout modules) |
| Rain sensor (digital out) | D5          | LOW = rain/wet detected on most modules |
| BH1750 light sensor SDA   | D2          | I2C data                                |
| BH1750 light sensor SCL   | D1          | I2C clock                               |
| Relay IN                  | D6          | Drives relay coil via NodeMCU logic     |

All sensor GND pins share the NodeMCU GND. Sensors run off the 3.3V rail;
the relay module usually needs its own 5V (many relay boards accept
3.3V logic level fine — check your specific module's datasheet).

## Power side (relay -> pump)

- Relay COM -> positive terminal of pump power supply (12V battery or
  solar-charged 18650 pack via a boost converter if your pump needs 12V)
- Relay NO (normally open) -> pump positive lead
- Pump negative -> straight back to battery negative
- NodeMCU is powered separately, either via USB power bank or a 5V
  buck converter off the same battery pack

## Solar charging

- Small 5-6V solar panel -> TP4056 charging module IN
- TP4056 OUT -> 18650 Li-ion cell
- 18650 -> boosted or regulated to whatever the NodeMCU VIN and pump
  circuit need (a simple boost converter module works for either)

## Enclosure notes

- Use a waterproof plastic box (IP65 or better) for the NodeMCU and
  relay. Silica gel packets inside help a lot during monsoon.
- Mount the soil moisture probe with only the sensing prongs in soil —
  keep the PCB/circuit part above ground.
- Keep the rain sensor's exposed grid facing up and unobstructed, away
  from sprinkler spray if you also run overhead irrigation.
- Route the pump power wires separately from the signal wires where
  possible to avoid electrical noise on the analog soil reading.

See the wiring diagram shared in chat for the visual layout.
