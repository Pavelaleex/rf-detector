/*
 * RF Sweeper — Phase 4, Test 02: onboard LCD
 * Hardware: Waveshare ESP32-C6-LCD-1.47, USB only.
 * No SD card, battery, or external modules are required.
 */

#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

static constexpr int PIN_LCD_MOSI = 6;
static constexpr int PIN_LCD_SCLK = 7;
static constexpr int PIN_LCD_CS   = 14;
static constexpr int PIN_LCD_DC   = 15;
static constexpr int PIN_LCD_RST  = 21;
static constexpr int PIN_LCD_BL   = 22;

static constexpr uint16_t LCD_NATIVE_WIDTH  = 172;
static constexpr uint16_t LCD_NATIVE_HEIGHT = 320;

Adafruit_ST7789 display(&SPI, PIN_LCD_CS, PIN_LCD_DC, PIN_LCD_RST);

static void drawTestPattern() {
  display.fillScreen(ST77XX_BLACK);

  const int bandWidth = display.width() / 4;
  display.fillRect(0,             0, bandWidth, display.height(), ST77XX_RED);
  display.fillRect(bandWidth,     0, bandWidth, display.height(), ST77XX_GREEN);
  display.fillRect(bandWidth * 2, 0, bandWidth, display.height(), ST77XX_BLUE);
  display.fillRect(bandWidth * 3, 0,
                   display.width() - bandWidth * 3, display.height(), ST77XX_WHITE);

  display.fillRoundRect(22, 38, display.width() - 44, 96, 10, ST77XX_BLACK);
  display.drawRoundRect(22, 38, display.width() - 44, 96, 10, ST77XX_YELLOW);

  display.setTextWrap(false);
  display.setTextColor(ST77XX_WHITE);
  display.setTextSize(3);
  display.setCursor(50, 54);
  display.print(F("RF SWEEPER"));

  display.setTextColor(ST77XX_GREEN);
  display.setTextSize(2);
  display.setCursor(88, 94);
  display.print(F("DISPLAY PASS"));

  display.drawPixel(0, 0, ST77XX_YELLOW);
  display.drawPixel(display.width() - 1, 0, ST77XX_YELLOW);
  display.drawPixel(0, display.height() - 1, ST77XX_YELLOW);
  display.drawPixel(display.width() - 1, display.height() - 1, ST77XX_YELLOW);
}

void setup() {
  Serial.begin(115200);
  const uint32_t waitStart = millis();
  while (!Serial && millis() - waitStart < 3000) {
    delay(10);
  }

  pinMode(PIN_LCD_BL, OUTPUT);
  digitalWrite(PIN_LCD_BL, LOW);

  SPI.begin(PIN_LCD_SCLK, -1, PIN_LCD_MOSI, PIN_LCD_CS);
  display.init(LCD_NATIVE_WIDTH, LCD_NATIVE_HEIGHT, SPI_MODE0);
  display.setRotation(1);  // 320 × 172 landscape
  drawTestPattern();

  // Waveshare recommends no more than 50% brightness for sustained use.
  analogWrite(PIN_LCD_BL, 128);

  Serial.println(F("RF Sweeper — Test 02: onboard display"));
  Serial.printf("Display geometry: %d x %d\n", display.width(), display.height());
  Serial.println(F("Inspect the screen; firmware cannot detect bad pixels or color errors."));
}

void loop() {
  static uint32_t seconds = 0;
  Serial.printf("[%lu] alive — display pattern active\n", (unsigned long)seconds++);
  delay(1000);
}
