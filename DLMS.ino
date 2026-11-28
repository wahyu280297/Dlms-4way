
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// Konfigurasi TFT ST7735
#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8

Adafruit_ST7735 tft = Adafruit_ST7735(
  TFT_CS, TFT_DC, TFT_RST
);

void setup() {
  Serial.begin(115200);

  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(2);
  tft.setCursor(10, 15);
  tft.println("DLMS 4-WAY");

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 55);
  tft.println("ESP32-S3 N16R8");

  tft.setCursor(10, 75);
  tft.println("DSP AUDIO SYSTEM");

  tft.setTextColor(ST77XX_YELLOW);
  tft.setCursor(10, 105);
  tft.println("SYSTEM READY");
}

void loop() {
}
