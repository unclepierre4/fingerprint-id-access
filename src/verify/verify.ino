// Verification sketch: card tap, then fingerprint must match the same person.
#include <SPI.h>
#include <MFRC522.h>
#include <EEPROM.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_Fingerprint.h>

#define SS_PIN 10
#define RST_PIN 9
#define GREEN_LED 6
#define RED_LED 7
#define BUZZER 8  // assumes an active buzzer

const uint8_t MAX_USERS = 50;  // keep the same as enroll.ino
const uint8_t UID_LEN = 4;
const unsigned long FINGER_TIMEOUT_MS = 10000UL;

MFRC522 rfid(SS_PIN, RST_PIN);
SoftwareSerial fpSerial(2, 3);
Adafruit_Fingerprint finger(&fpSerial);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // try 0x3F if the screen stays blank

bool idleShown = false;

int slotAddr(uint8_t id) { return (id - 1) * UID_LEN; }

uint8_t findByUid(const byte *uid) {
  for (uint8_t id = 1; id <= MAX_USERS; id++) {
    bool same = true;
    for (uint8_t i = 0; i < UID_LEN; i++)
      if (EEPROM.read(slotAddr(id) + i) != uid[i]) { same = false; break; }
    if (same) return id;
  }
  return 0;
}

void show(const char *l1, const char *l2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(l1);
  lcd.setCursor(0, 1);
  lcd.print(l2);
}

void beep(unsigned int ms) {
  digitalWrite(BUZZER, HIGH);
  delay(ms);
  digitalWrite(BUZZER, LOW);
}

void grant(uint8_t id) {
  show("ACCESS GRANTED", "");
  digitalWrite(GREEN_LED, HIGH);
  beep(200);
  Serial.print(F("GRANTED id="));
  Serial.println(id);
  delay(2000);
  digitalWrite(GREEN_LED, LOW);
  idleShown = false;
}

void deny(const char *reason) {
  show("ACCESS DENIED", reason);
  digitalWrite(RED_LED, HIGH);
  for (uint8_t i = 0; i < 3; i++) { beep(100); delay(100); }
  Serial.print(F("DENIED: "));
  Serial.println(reason);
  delay(2000);
  digitalWrite(RED_LED, LOW);
  idleShown = false;
}

// 1 = match, 0 = no match, -1 = timeout
int verifyFinger(uint8_t expectedId) {
  unsigned long start = millis();
  while (millis() - start < FINGER_TIMEOUT_MS) {
    if (finger.getImage() != FINGERPRINT_OK) continue;
    if (finger.image2Tz() != FINGERPRINT_OK) continue;
    uint8_t p = finger.fingerFastSearch();
    if (p == FINGERPRINT_OK) return (finger.fingerID == expectedId) ? 1 : 0;
    if (p == FINGERPRINT_NOTFOUND) return 0;
  }
  return -1;
}

void setup() {
  Serial.begin(9600);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  lcd.init();
  lcd.backlight();
  SPI.begin();
  rfid.PCD_Init();
  finger.begin(57600);
  if (!finger.verifyPassword()) {
    show("Sensor error", "Check wiring");
    while (true) {}
  }
}

void loop() {
  if (!idleShown) {
    show("Tap ID card", "");
    idleShown = true;
  }
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  byte uid[UID_LEN];
  bool sizeOk = (rfid.uid.size == UID_LEN);
  if (sizeOk) memcpy(uid, rfid.uid.uidByte, UID_LEN);
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  if (!sizeOk) { deny("Bad card type"); return; }
  uint8_t id = findByUid(uid);
  if (id == 0) { deny("Not enrolled"); return; }

  show("Scan finger", "within 10 sec");
  int r = verifyFinger(id);
  if (r == 1) grant(id);
  else if (r == 0) deny("Finger mismatch");
  else deny("Timed out");
}
