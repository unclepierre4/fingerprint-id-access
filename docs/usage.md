# Usage

## Setup
1. Install the libraries: Adafruit Fingerprint Sensor Library, MFRC522, LiquidCrystal I2C.
2. Wire the board as in wiring.md.
3. Upload src/enroll/enroll.ino and open Serial Monitor (9600 baud, Newline).

## Enrol a student (admin)
1. Type 1, then an ID number (1-50).
2. Tap the card, then scan the same finger twice.

## Run verification
1. Upload src/verify/verify.ino.
2. A student taps their card, then scans their finger within 10 seconds.
3. Green LED and beep mean access granted. Red LED means denied.

## Test checklist
- [ ] Sensor detected on startup
- [ ] Card read and enrolled
- [ ] Correct finger accepted
- [ ] Wrong finger rejected
- [ ] Unenrolled card rejected
