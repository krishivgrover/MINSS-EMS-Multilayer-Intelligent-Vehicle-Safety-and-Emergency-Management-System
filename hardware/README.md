# Hardware reference

The block diagram and schematic are extracted from figures 5.1 and 5.2 of the original report. They are reference images, not editable KiCad source. The schematic image appears to show an Arduino Nano symbol while the report and firmware name the UNO. Verify the physical board, pin mapping and power rails against the actual build. The schematic is low-resolution and should not be used as a manufacturing file.

## Electrical precautions

- Use a regulated, module-appropriate supply for SIM900A capable of handling transmission current peaks; do not power it from the Arduino 5 V output.
- Verify GPS/GSM UART voltage levels, use level shifting if needed and connect common grounds.
- Use a suitable transistor or relay module and flyback protection for inductive loads. Do not directly drive a relay coil from an Arduino pin.
- Verify whether the relay module is active HIGH or active LOW with the load disconnected. The sketch assumes HIGH allows normal motor operation.
- Use only a small, isolated low-voltage motor/load on the bench. Do not interface with a real vehicle.
- MQ-3 readings are uncalibrated ADC counts, not ppm or blood alcohol concentration.

The BOM is transcribed from report table 6.1; amounts are historical project estimates in INR, not current quotes. Native KiCad PCB, Gerber and schematic files were not recovered.

## Firmware pin mapping

| Module | Arduino UNO pin(s) used by the recovered sketch |
| --- | --- |
| MQ-3 analog output | A0 |
| MPU6050 | A4 SDA, A5 SCL (0x68) |
| I2C LCD | A4 SDA, A5 SCL (0x27) |
| NEO-6M GPS | D0 RX / D1 TX, hardware serial, 9600 baud |
| SIM900A GSM | D7 RX / D8 TX, software serial, 9600 baud |
| Motor relay driver | D9 (HIGH normal, LOW stop in firmware) |
| Buzzer driver | D10 (HIGH alarm) |

UART directions are from the Arduino perspective; connect module TX to Arduino RX and vice versa if required. The supplied visual wiring reference has different assignments for GPS, GSM, relay and buzzer, and includes LEDs not independently controlled by the sketch. Verify against the physical build before use.
