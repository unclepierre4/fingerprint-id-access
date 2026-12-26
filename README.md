# Fingerprint and Student ID Exam Access System

A low-cost prototype that verifies a student with two factors, an ID card and a fingerprint, before they enter or sit an exam. The goal is to discourage impersonation, where someone writes an exam for another student.

## Status
Prototype in progress. Hardware is chosen and a wiring plan is done. Firmware is being written.

## Hardware
- Arduino Uno R3
- R307 / AS608 fingerprint sensor
- RC522 RFID reader and MIFARE cards (stand-ins for student ID cards)
- 16x2 I2C LCD, LEDs, buzzer, breadboard

## How it works
1. Enrolment: an admin taps a card and scans a finger twice. The card UID is linked to a fingerprint ID.
2. Verification: the student taps their card, then scans their finger.
3. Access is granted only if the fingerprint matches the one linked to that card.

## Wiring
See docs/wiring.md

## Privacy
No real student or biometric data is stored in this repo. Fingerprint templates stay on the sensor, never on GitHub. Real use would need student consent and institutional approval.

## Limitations
- Small capacity (the sensor holds limited templates)
- Optical sensors can be fooled by poor-quality fingerprints
- Real student IDs must be checked for RFID compatibility

## Roadmap
- [ ] Enrolment firmware
- [ ] Verification firmware
- [ ] Event log with timestamps (RTC and SD)
- [ ] Admin master card
- [ ] Upgrade to ESP32 with a simple web dashboard

## License
MIT
