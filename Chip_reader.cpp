#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

// ==================== SETTINGS ====================

#define RFID_SS_PIN    5       // RC522 pin SDA
#define RFID_RST_PIN   22      // RC522 pin RST
#define COOLDOWN_MS    2000    // time to ignore the card after a scan

// ID of the card that is allowed
static const byte ALLOWED_UID[] = {0xCA, 0x3C, 0x43, 0x32};

// ==================== RFID COMPONENT ====================

// What Rfid_read() can tell you
typedef enum {
  RFID_NO_CARD,        // nothing scanned
  RFID_VALID_CARD,     // the allowed card
  RFID_INVALID_CARD    // a different card
} RfidResult;

static MFRC522 rfid(RFID_SS_PIN, RFID_RST_PIN);
static unsigned long lastScanTime = 0;
static bool coolingDown = false;

// Checks if the card on the reader is the allowed card
static bool Rfid_isAllowedCard() {
  if (rfid.uid.size != sizeof(ALLOWED_UID)) {
    return false;
  }
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] != ALLOWED_UID[i]) {
      return false;
    }
  }
  return true;
}

// Sets up the reader. Call once at the start.
void Rfid_init() {
  SPI.begin();
  rfid.PCD_Init();
}

// Checks the reader for a card. Returns immediately (no waiting).
RfidResult Rfid_read() {
  // Ignore the card for a moment after a scan, so it doesn't repeat
  if (coolingDown && (millis() - lastScanTime < COOLDOWN_MS)) {
    return RFID_NO_CARD;
  }
  coolingDown = false;

  // Is there a card we can read?
  if (!rfid.PICC_IsNewCardPresent()) return RFID_NO_CARD;
  if (!rfid.PICC_ReadCardSerial())   return RFID_NO_CARD;

  RfidResult result = Rfid_isAllowedCard() ? RFID_VALID_CARD : RFID_INVALID_CARD;

  // Stop talking to this card and start the cooldown
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  lastScanTime = millis();
  coolingDown = true;

  return result;
}

// ==================== MAIN PROGRAM ====================

void setup() {
  Serial.begin(115200);
  Rfid_init();
  Serial.println("Ready. Tap a card on the reader...");
}

void loop() {
  RfidResult result = Rfid_read();

  if (result == RFID_VALID_CARD) {
    Serial.println("Welcome!");
  } else if (result == RFID_INVALID_CARD) {
    Serial.println("ERROR: Unknown card. Access denied.");
  }
}