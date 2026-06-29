# WiFi Sensor VTMS

## Description
This project uses ESP8266 to read Modbus RTU registers from a VTMS device through RS485 and publish the values to an MQTT broker.

## Hardware Used
- ESP8266 NodeMCU
- SP485 RS485 Module
- VTMS Device

## Communication
- Modbus RTU
- RS485
- MQTT
- WiFi

## Registers
| Name | Address |
|--------|---------|
| rad1 | 1036 |
| rad2 | 1038 |
| rad3 | 1040 |
| axl2 | 2058 |

## MQTT Topics
- vtms/rad1
- vtms/rad2
- vtms/rad3
- vtms/axl2

## Author
Lakshmi Kanth
