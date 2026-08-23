/*
 * RF Sweeper — Phase 4, Test 02: physical pad → GPIO mapper
 *
 * Waveshare documents which GPIOs the LCD and SD card use internally, but NOT
 * which header pad corresponds to which GPIO. This sketch closes that gap.
 *
 * METHOD
 *   Drive one GPIO as a 1 Hz square wave, then walk the multimeter along the
 *   header pads on DC volts. The pad alternating between ~3.3 V and ~0 V is
 *   that GPIO. Write it down. Repeat.
 *
 * CONNECT NOTHING except the USB-C cable and your multimeter probes.
 * Driving a pin that is wired to something else can short an output.
 *
 * COMMANDS (type into the serial monitor, then Enter)
 *   <number>   drive that GPIO as a square wave
 *   s          auto-scan every safe GPIO, 4 s each
 *   x          stop, release all pins
 *   ?          reprint this help
 */

#include <Arduino.h>

struct ReservedPin {
  int gpio;
  const char *use;
};

// Documented internal assignments on the ESP32-C6-LCD-1.47, plus the chip's
// own USB pins. Driving these is allowed but warned about: 12/13 will drop
// the USB link outright.
static const ReservedPin RESERVED[] = {
  { 4,  "SD CS" },
  { 5,  "SD MISO" },
  { 6,  "LCD MOSI / SD MOSI" },
  { 7,  "LCD SCLK / SD SCLK" },
  { 8,  "RGB LED" },
  { 12, "USB D-  *** will break the serial link ***" },
  { 13, "USB D+  *** will break the serial link ***" },
  { 14, "LCD CS" },
  { 15, "LCD DC" },
  { 16, "UART0 TX (typical)" },
  { 17, "UART0 RX (typical)" },
  { 21, "LCD reset" },
  { 22, "LCD backlight" },
};
static const size_t RESERVED_COUNT = sizeof(RESERVED) / sizeof(RESERVED[0]);

// Candidates expected to be free and broken out. Verify against the silkscreen.
static const int SAFE[] = { 0, 1, 2, 3, 9, 10, 11, 18, 19, 20, 23 };
static const size_t SAFE_COUNT = sizeof(SAFE) / sizeof(SAFE[0]);

static const uint32_t TOGGLE_MS   = 500;   // half period → 1 Hz square wave
static const uint32_t SCAN_HOLD_MS = 4000; // time spent on each pin when scanning

enum Mode { IDLE, DRIVE, SCAN };

static Mode     mode        = IDLE;
static int      activePin   = -1;
static size_t   scanIndex   = 0;
static bool     level       = false;
static uint32_t lastToggle  = 0;
static uint32_t lastAdvance = 0;

static const char *reservedUse(int gpio) {
  for (size_t i = 0; i < RESERVED_COUNT; i++) {
    if (RESERVED[i].gpio == gpio) return RESERVED[i].use;
  }
  return nullptr;
}

static void releasePin() {
  if (activePin >= 0) {
    pinMode(activePin, INPUT);  // high-Z, so nothing is left driven
    activePin = -1;
  }
}

static void drivePin(int gpio) {
  releasePin();
  activePin  = gpio;
  level      = false;
  lastToggle = millis();
  pinMode(activePin, OUTPUT);
  digitalWrite(activePin, LOW);

  const char *use = reservedUse(gpio);
  Serial.printf("\n>>> Driving GPIO %d at 1 Hz. Probe the pads on DC volts.\n", gpio);
  if (use) {
    Serial.printf("    WARNING: GPIO %d is documented as: %s\n", gpio, use);
  }
}

static void printHelp() {
  Serial.println();
  Serial.println(F("=== RF Sweeper — Test 02: pad → GPIO mapper ==="));
  Serial.println(F("Drive a pin, then walk the multimeter along the header."));
  Serial.println(F("The pad swinging between ~3.3 V and ~0 V is that GPIO."));
  Serial.println();
  Serial.println(F("  <number>  drive that GPIO"));
  Serial.println(F("  s         auto-scan the safe pins, 4 s each"));
  Serial.println(F("  x         stop and release"));
  Serial.println(F("  ?         this help"));
  Serial.println();
  Serial.print(F("Safe candidates: "));
  for (size_t i = 0; i < SAFE_COUNT; i++) Serial.printf("%d ", SAFE[i]);
  Serial.println();
  Serial.println(F("Reserved (documented internal use):"));
  for (size_t i = 0; i < RESERVED_COUNT; i++) {
    Serial.printf("  GPIO %-2d  %s\n", RESERVED[i].gpio, RESERVED[i].use);
  }
  Serial.println();
}

static void handleCommand(String cmd) {
  cmd.trim();
  if (cmd.length() == 0) return;

  if (cmd == "?") {
    printHelp();
    return;
  }
  if (cmd == "x" || cmd == "X") {
    mode = IDLE;
    releasePin();
    Serial.println(F(">>> Stopped. All pins released."));
    return;
  }
  if (cmd == "s" || cmd == "S") {
    mode        = SCAN;
    scanIndex   = 0;
    lastAdvance = millis();
    Serial.println(F(">>> Auto-scan started."));
    drivePin(SAFE[scanIndex]);
    return;
  }

  // Anything else must parse as a plain GPIO number.
  for (unsigned i = 0; i < cmd.length(); i++) {
    if (!isDigit(cmd[i])) {
      Serial.printf("?? Unrecognised command '%s'. Type ? for help.\n", cmd.c_str());
      return;
    }
  }

  int gpio = cmd.toInt();
  if (gpio < 0 || gpio > 23) {
    Serial.printf("?? GPIO %d is out of the range this sketch will drive (0-23).\n", gpio);
    return;
  }

  mode = DRIVE;
  drivePin(gpio);
}

void setup() {
  Serial.begin(115200);
  const uint32_t start = millis();
  while (!Serial && (millis() - start) < 3000) delay(10);
  delay(200);

  printHelp();
}

void loop() {
  // Non-blocking command intake.
  static String buffer;
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (buffer.length()) {
        handleCommand(buffer);
        buffer = "";
      }
    } else {
      buffer += c;
      if (buffer.length() > 16) buffer = "";  // ignore runaway input
    }
  }

  const uint32_t now = millis();

  // Square wave on the active pin.
  if (activePin >= 0 && (now - lastToggle) >= TOGGLE_MS) {
    lastToggle = now;
    level      = !level;
    digitalWrite(activePin, level ? HIGH : LOW);
  }

  // Advance the scan.
  if (mode == SCAN && (now - lastAdvance) >= SCAN_HOLD_MS) {
    lastAdvance = now;
    scanIndex++;
    if (scanIndex >= SAFE_COUNT) {
      mode = IDLE;
      releasePin();
      Serial.println(F(">>> Scan complete. All pins released."));
    } else {
      drivePin(SAFE[scanIndex]);
    }
  }
}
