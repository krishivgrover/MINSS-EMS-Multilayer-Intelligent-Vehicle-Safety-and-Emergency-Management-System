# MINSS–EMS | Intelligent Vehicle Safety System

**An Arduino-based embedded systems project that detects alcohol vapour and abnormal vehicle tilt, triggers local safety alerts, stops a demonstration motor and sends GPS-based emergency notifications via GSM.**

![Arduino UNO](https://img.shields.io/badge/Arduino-UNO-00878F?logo=arduino&logoColor=white) ![Embedded C++](https://img.shields.io/badge/Embedded-C%2B%2B-00599C?logo=cplusplus&logoColor=white) ![Hardware prototype](https://img.shields.io/badge/Hardware-Prototype-2C854E) ![GPS and GSM](https://img.shields.io/badge/Communication-GPS%20%2B%20GSM-555555)

<p align="center"><img src="images/accident-alert-prototype.jpg" width="740" alt="Assembled vehicle safety prototype displaying Accident Alert on its LCD"></p>

<p align="center"><b>Multilayer Intelligent Vehicle Safety and Emergency Management System (MINSS–EMS)</b><br>B.Tech Electronics & Communication Engineering · Final-year team project</p>

[Watch the prototype demo](videos/demo-02.mp4) · [Explore the hardware](#hardware) · [View the Arduino code](firmware/VehicleSafety/VehicleSafety.ino) · [See the results](#prototype-results)

## Project overview

Road-safety incidents can require both immediate local intervention and rapid communication with an emergency contact. MINSS–EMS combines sensor inputs, embedded decision logic, local alerts and remote notifications in a compact proof-of-concept vehicle prototype.

| Feature | Implementation |
| --- | --- |
| Alcohol sensing | MQ-3 sensor with an analog threshold |
| Possible accident detection | MPU6050 accelerometer-based tilt monitoring |
| Location tracking | NEO-6M GPS with latitude and longitude |
| Emergency notification | SIM900A GSM SMS with a location link, when available |
| Local alerts | 16×2 I2C LCD and buzzer |
| Safety response | Relay-controlled low-voltage demonstration motor |

## Engineering skills demonstrated

- **Embedded firmware:** Arduino, Embedded C/C++, sensor sampling, threshold logic and latched event handling.
- **Hardware integration:** Analog sensors, I2C peripherals, UART modules, relay and buzzer interfaces.
- **Communication:** I2C, hardware/software serial, GPS NMEA parsing and GSM AT commands.
- **Electronics prototyping:** Circuit integration, PCB assembly, soldering, wiring and module-level testing.
- **System development:** Hardware/software integration, troubleshooting and prototype demonstration.

## System architecture

<p align="center"><img src="hardware/block-diagram.png" width="680" alt="Original MINSS–EMS system block diagram"></p>

```mermaid
flowchart LR
    A[MQ-3 alcohol sensor] --> C[Arduino UNO]
    B[MPU6050 tilt sensor] --> C
    G[NEO-6M GPS] --> C
    C --> D[LCD and buzzer]
    C --> E[Motor relay]
    C --> F[SIM900A GSM]
    F --> H[Emergency contact SMS]
```

**Working principle:** The Arduino continuously reads alcohol and tilt values. If either threshold is exceeded, it latches an emergency state, activates the buzzer, displays an alert, stops the demonstration motor and attempts to send a single SMS to the configured contact. Resetting the controller clears the latched state.

| Detection condition in the sketch | Response |
| --- | --- |
| MQ-3 reading > 350 ADC counts | Alcohol alert |
| Absolute calculated tilt > 45° | Possible accident alert |
| Valid GPS fix available | Include a Google Maps location link in SMS |
| No valid GPS fix | Send an unavailable-location message instead |

The raw ADC threshold is not a calibrated breath-alcohol concentration. The tilt threshold is a prototype event indicator, not validated crash classification.

## Prototype results

| Alcohol alert | Possible accident alert |
| :---: | :---: |
| <img src="images/alcohol-alert.png" width="340" alt="LCD showing Drunk Driver alert"> | <img src="images/accident-alert.png" width="340" alt="LCD showing Accident Alert"> |
| Alcohol threshold warning | Tilt threshold warning |

The original project photographs show both LCD warning states. The firmware implements the relay and SMS response; no measured detection accuracy, latency or SMS delivery reliability is claimed.

### Demonstration videos

| Recording | What to explore | Watch |
| --- | --- | --- |
| Demo 1 | Close-up of the powered prototype | [10 s MP4](videos/demo-01.mp4) |
| Demo 2 | Extended bench demonstration | [81 s MP4](videos/demo-02.mp4) |
| Demo 3 | Sensor and hardware interaction | [18 s MP4](videos/demo-03.mp4) |

All recordings are from the supplied project media. The clips are muted for privacy, and phone-screen portions of demos 1 and 3 have been cropped/omitted. GitHub may require downloading an MP4 for playback.

## Hardware

| Component | Role |
| --- | --- |
| Arduino UNO | Central microcontroller |
| MQ-3 | Alcohol-vapour sensing |
| MPU6050 | Acceleration-based tilt estimate |
| NEO-6M GPS | Position acquisition |
| SIM900A GSM | SMS communication |
| 16×2 I2C LCD | Status and alerts |
| Relay, buzzer, transistor circuitry | Demonstration motor switching and local alarm |

### Circuit reference and PCB

<p align="center"><img src="hardware/minss-ems-wiring-reference.webp" width="760" alt="Illustrated MINSS–EMS hardware wiring reference"></p>

**Wiring note:** This illustration is a visual reference. Its UART, relay and buzzer pin assignments differ from the recovered sketch, and its independent LED connections are not implemented in the sketch. Use the [firmware connection table](hardware/README.md) and verify the actual prototype before applying power.

| PCB copper-side assembly | Integrated prototype |
| :---: | :---: |
| <img src="images/pcb-copper-side-01.jpg" width="340" alt="PCB copper traces and soldered connections"> | <img src="images/prototype-assembly.jpg" width="260" alt="Vehicle chassis with assembled electronics"> |

[Second PCB view](images/pcb-copper-side-02.jpg) · [Prototype top view](images/prototype-top.png) · [Prototype overview](images/prototype-overview.png) · [Original schematic](hardware/schematic.png) · [Bill of materials](hardware/bom.csv)

## Getting started

1. Open [`VehicleSafety.ino`](firmware/VehicleSafety/VehicleSafety.ino) using Arduino IDE.
2. Install `TinyGPSPlus` and a compatible `LiquidCrystal_I2C` library. Select the Arduino Uno AVR board and appropriate serial port.
3. Copy [`config.example.h`](firmware/VehicleSafety/config.example.h) to `config.h` in the same sketch directory. Enter a consenting test recipient in international format:

   ```cpp
   // Input your emergency number here
   static const char EMERGENCY_PHONE[] = "";
   ```

   The empty default disables SMS. The local `config.h` is ignored by Git; never commit a real phone number.
4. Verify the [hardware connections and power requirements](hardware/README.md). Disconnect the GPS from D0/D1 while uploading if necessary.
5. Upload the sketch and use the [bench test checklist](tests/bench-test-plan.md) with an isolated low-voltage demonstration load.

## Repository layout

```text
MINSS-EMS/
├── firmware/VehicleSafety/   Arduino sketch and configuration example
├── hardware/                Architecture, wiring reference, schematic and BOM
├── images/                  Prototype, PCB and LCD test photographs
├── videos/                  Three privacy-filtered MP4 demonstrations
├── docs/                    Firmware notes and project scope
├── tests/                   Manual bench-test checklist
└── README.md                Project overview and setup guide
```

## Scope and future improvements

This is an educational bench prototype, not a certified automotive safety device. The recovered firmware has not been independently compiled or bench-tested during repository preparation. Future work includes sensor calibration and filtering, multi-axis crash classification, GPS fix freshness checks, GSM response/retry handling and fail-safe design. The relay must never be connected to a real vehicle's safety-critical systems or ignition.

For implementation details, see [firmware notes](docs/firmware-notes.md). Native KiCad and Gerber files are not included; the hardware files are reference images.

## Credits

Final-year B.Tech ECE team project · Deenbandhu Chhotu Ram University of Science and Technology (DCRUST), Murthal. Repository prepared as a technical portfolio showcase. No open-source license has been selected; obtain team approval before making the repository public or granting reuse rights.
