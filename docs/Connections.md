# ESP32 IoT Health Monitor – Connections

This document lists all the connections used in the Wokwi simulation.

---

## Components
- ESP32 Devkit C V4
- DS18B20 Temperature Sensor
- Potentiometer (used as simulated Pulse Sensor)
- Mini Breadboard

---

## Pin Connections

### ESP32 ↔ DS18B20 (Temperature Sensor)
| ESP32 Pin | DS18B20 Pin | Description |
|-----------|-------------|-------------|
| 3V3       | VCC         | Power supply (3.3V) |
| GND       | GND         | Ground |
| GPIO 4    | DQ          | Data line (with internal pull-up resistor) |

### ESP32 ↔ Potentiometer (Pulse Simulation)
| ESP32 Pin | Potentiometer Pin | Description |
|-----------|-------------------|-------------|
| 3V3       | VCC               | Power supply |
| GND       | GND               | Ground |
| GPIO 34   | SIG               | Analog input (simulated heart rate) |

### ESP32 ↔ Serial Monitor
| ESP32 Pin | Serial Monitor Pin |
|-----------|---------------------|
| TX        | RX                  |
| RX        | TX                  |

---

## Notes
- The potentiometer simulates pulse sensor values. Turning the knob changes the ADC reading on GPIO34, which is mapped to BPM (60–120).
- DS18B20 requires a **4.7kΩ pull-up resistor** between VCC and DQ. (Wokwi handles this internally if you enable the part.)
- Serial monitor is connected for debugging and monitoring values.
