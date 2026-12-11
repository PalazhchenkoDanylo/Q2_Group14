#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN  5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);

// We will fill in your card's ID here later
byte validUID[] = {0xCA, 0x3C, 0x43, 0x32};

bool isValidCard() {
  if (rfid.uid.size != sizeof(validUID)) return false;
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] != validUID[i]) return false;
  }
  return true;
}

void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println();
  Serial.println("Ready. Tap a card on the reader...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("Card ID:");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0x0" : " 0x");
    Serial.print(rfid.uid.uidByte[i], HEX);
  }
  Serial.println();

  if (isValidCard()) {
    Serial.println("Welcome!");
  } else {
    Serial.println("ERROR: Unknown card. Access denied.");
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(2000);
}

// i might change something in the future for the API