/*
 * RF Sweeper — Phase 4, Test 01: board identity
 *
 * Proves three things before anything is wired to the board:
 *   1. The toolchain builds and flashes.
 *   2. The USB CDC serial link works.
 *   3. The chip is actually an ESP32-C6 with the expected flash size.
 *
 * CONNECT NOTHING except a USB-C data cable.
 *
 * Expected serial output at 115200: a one-time report, then a heartbeat
 * line once per second. See README.md for pass criteria.
 */

#include <Arduino.h>

// What we believe we bought. Test 01 fails loudly if reality disagrees.
static const char *EXPECTED_MODEL      = "ESP32-C6";
static const uint32_t EXPECTED_FLASH_B = 8 * 1024 * 1024;  // 8 MB, verified on received board

static bool identityOk = false;

static void printSeparator() {
  Serial.println(F("------------------------------------------------"));
}

// Returns true only if the chip matches what the BOM says it should be.
static bool reportIdentity() {
  const char *model  = ESP.getChipModel();
  uint32_t flashSize = ESP.getFlashChipSize();
  uint64_t mac       = ESP.getEfuseMac();

  printSeparator();
  Serial.println(F("RF Sweeper — Test 01: board identity"));
  printSeparator();

  Serial.printf("Chip model    : %s\n", model);
  Serial.printf("Revision      : %u\n", ESP.getChipRevision());
  Serial.printf("Cores         : %u\n", ESP.getChipCores());
  Serial.printf("CPU frequency : %lu MHz\n", (unsigned long)ESP.getCpuFreqMHz());
  Serial.printf("Flash size    : %lu bytes (%lu MB)\n",
                (unsigned long)flashSize, (unsigned long)(flashSize / (1024UL * 1024UL)));
  Serial.printf("Free heap     : %lu bytes\n", (unsigned long)ESP.getFreeHeap());
  Serial.printf("SDK version   : %s\n", ESP.getSdkVersion());

  // eFuse MAC is 48 bits; print it as the six bytes people actually recognise.
  Serial.printf("eFuse MAC     : %02X:%02X:%02X:%02X:%02X:%02X\n",
                (uint8_t)(mac >> 40), (uint8_t)(mac >> 32), (uint8_t)(mac >> 24),
                (uint8_t)(mac >> 16), (uint8_t)(mac >> 8),  (uint8_t)mac);

  printSeparator();

  bool modelOk = (strstr(model, EXPECTED_MODEL) != nullptr);
  bool flashOk = (flashSize == EXPECTED_FLASH_B);

  if (!modelOk) {
    Serial.printf("FAIL: expected a %s, got '%s'.\n", EXPECTED_MODEL, model);
    Serial.println(F("      Wrong board, or wrong FQBN selected at build time."));
  }
  if (!flashOk) {
    Serial.printf("WARN: expected %lu bytes of flash, got %lu.\n",
                  (unsigned long)EXPECTED_FLASH_B, (unsigned long)flashSize);
    Serial.println(F("      Not fatal, but the board may not be the one we specced."));
  }

  if (modelOk && flashOk) {
    Serial.println(F("PASS: board identity matches the BOM."));
    Serial.println(F("Next: onboard display verification"));
  }
  printSeparator();

  return modelOk && flashOk;
}

void setup() {
  Serial.begin(115200);

  // USB CDC enumerates a moment after boot. Wait for the host, but never
  // block forever — the board must still run when powered from a battery
  // with no computer attached.
  const uint32_t start = millis();
  while (!Serial && (millis() - start) < 3000) {
    delay(10);
  }
  delay(200);  // let the host terminal attach before the first write

  identityOk = reportIdentity();
}

void loop() {
  // Heartbeat proves the board is alive and the link is still up, which
  // distinguishes "crashed" from "finished printing".
  static uint32_t seconds = 0;
  Serial.printf("[%lu] alive — identity %s\n",
                (unsigned long)seconds++, identityOk ? "OK" : "FAILED");
  delay(1000);
}
