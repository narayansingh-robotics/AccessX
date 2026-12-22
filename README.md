# AccessX — ESP32 RFID Smart Door Access System

AccessX is a prototype smart door access system built with an **ESP32**, **RC522 RFID reader**, **16×2 LCD**, **RGB status LED**, **buzzer**, and **servo motor**. It reads an RFID card, checks its UID against an authorized UID, displays the result, and rotates the servo to unlock the door for an authorized card.

![AccessX prototype](WhatsApp%20Image%202026-07-12%20at%2009.48.39.jpeg)

## Features

- RFID card detection and UID verification using the RC522 reader
- Clear LCD prompts: `Scan Your Card`, `Card Detected`, `Access Granted`, and `Access Denied`
- Servo-controlled locking mechanism
  - Locked position: `0°`
  - Unlocked position: `90°`
  - Automatically relocks after 5 seconds
- RGB LED status indication
- Serial Monitor output for debugging and reading card UIDs
- Project report and prototype photos included in this repository

## Hardware

| Component | Purpose |
|---|---|
| ESP32 development board | Main controller |
| RC522 RFID reader | Reads RFID card/tag UIDs |
| RFID card or tag | Access credential |
| Servo motor | Door locking/unlocking mechanism |
| 16×2 LCD | User prompts and access status |
| RGB LED | Visual status indication |
| Buzzer | Audible feedback hardware |
| Breadboard and jumper wires | Prototype connections |
| Suitable power supply | Powers the ESP32 and peripherals |

## Pin Connections

| Module | Pin | ESP32 GPIO |
|---|---|---:|
| RC522 | SS / SDA | 5 |
| RC522 | RST | 4 |
| RC522 | SCK, MOSI, MISO | ESP32 SPI bus |
| LCD | RS | 13 |
| LCD | EN | 12 |
| LCD | D4 | 14 |
| LCD | D5 | 27 |
| LCD | D6 | 26 |
| LCD | D7 | 25 |
| RGB LED | Red | 16 |
| RGB LED | Green | 17 |
| RGB LED | Blue | 22 |
| Buzzer | Signal | 32 |
| Servo | Signal | 21 |

> Check your LCD, RGB LED, servo, and RC522 wiring and voltage requirements before powering the circuit. Use appropriate resistors for LEDs and a suitable supply for the servo.

## Software

The firmware is written in the Arduino framework for ESP32 and uses:

- `SPI`
- `MFRC522`
- `LiquidCrystal`
- `ESP32Servo`

Main sketch: [`ACCESS_X_RFID_PROJECT.ino`](ACCESS_X_RFID_PROJECT.ino)

## How It Works

1. The LCD displays `Scan Your Card`.
2. When a card is presented, the RC522 reads its UID.
3. The firmware compares the UID with the authorized UID configured in the sketch.
4. If the UID matches:
   - The LCD displays `Access Granted`.
   - The status LED changes.
   - The servo rotates to the unlocked position for 5 seconds.
   - The servo returns to the locked position.
5. If the UID does not match:
   - The LCD displays `Access Denied`.
   - The door remains locked.

## Setup

1. Install the Arduino IDE and ESP32 board support.
2. Install the `MFRC522` and `ESP32Servo` libraries.
3. Connect the hardware using the pin table above.
4. Open `ACCESS_X_RFID_PROJECT.ino`.
5. Copy `config.example.h` to `config.h` and put the UID of your own authorized card in `config.h`. That file is git-ignored, so your real UID is never committed. (To read a card's UID, upload once and scan it while watching Serial Monitor at **115200 baud**.)
6. Select your ESP32 board and port.
7. Upload the sketch.
8. Open Serial Monitor at **115200 baud** to view debugging output.

## Project Files

- [`ACCESS_X_RFID_PROJECT.ino`](ACCESS_X_RFID_PROJECT.ino) — ESP32 firmware
- [`config.example.h`](config.example.h) — template for the local, git-ignored authorized-card config
- [`AccessX_Project_Report.docx`](AccessX_Project_Report.docx) — project report
- Prototype photos are included in the repository root.

## Prototype Photos

![AccessX prototype photo 2](WhatsApp%20Image%202026-07-12%20at%2009.48.40%20%281%29.jpeg)

![AccessX prototype photo 3](WhatsApp%20Image%202026-07-12%20at%2009.48.40%20%282%29.jpeg)

![AccessX prototype photo 4](WhatsApp%20Image%202026-07-12%20at%2009.48.40%20%283%29.jpeg)

![AccessX prototype photo 5](WhatsApp%20Image%202026-07-12%20at%2009.48.41.jpeg)

## Security Note

AccessX is an educational prototype. A basic RFID UID can be copied and should not be treated as a production-grade credential. The authorized UID is kept in a local, git-ignored `config.h` rather than in the committed sketch; any UID that was committed to a public repository in the past should be treated as exposed and replaced for real use. A real deployment should add stronger authentication, secure credential storage, access logs, tamper detection, backup power, and a safe manual override.

## Future Improvements

- Support multiple authorized users
- Admin mode for adding/removing cards
- Access history with timestamps
- Keypad PIN as a second factor
- Wi-Fi alerts and remote monitoring
- Database-backed user management
- Battery backup and fail-safe locking

## License

This project is available under the [MIT License](LICENSE).
