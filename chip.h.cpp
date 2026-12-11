// rfid.h
// API of the RFID card reader component (ESP32 + RC522)
//
// How to use:
//   1. Call Rfid_init() once at the start (in setup).
//   2. Call Rfid_read() over and over (in loop) and act on the result.

#ifndef RFID_H
#define RFID_H

// Possible results of Rfid_read()
typedef enum {
  RFID_NO_CARD,       // no card was scanned
  RFID_VALID_CARD,    // the allowed card was scanned
  RFID_INVALID_CARD   // a different card was scanned
} RfidResult;

// Sets up the card reader.
// Call this once at the start of the program.
void Rfid_init(void);

// Checks the reader for a card.
// Returns immediately (does not wait for a card).
// Returns: RFID_NO_CARD, RFID_VALID_CARD or RFID_INVALID_CARD
RfidResult Rfid_read(void);

#endif