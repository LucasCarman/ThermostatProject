#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <Adafruit_AHTX0.h>
#include "../data/icons/image.h"
// Panel configuration
#define PANEL_RES_X 64
#define PANEL_RES_Y 32
#define PANEL_CHAIN 1

// Custom HUB75 Pinout (Updated for boards without GPIO 16/17)
#define R1_PIN 25
#define G1_PIN 26
#define B1_PIN 27

#define R2_PIN 14
#define G2_PIN 13
#define B2_PIN 32

#define A_PIN 33
#define B_PIN 4
#define C_PIN 5   // Swapped from GPIO 16
#define D_PIN 15  // Swapped from GPIO 17
#define E_PIN -1  // Not used on 64x32 (1/16 scan) panels

#define LAT_PIN 23
#define OE_PIN 19
#define CLK_PIN 18

Adafruit_AHTX0 aht;
MatrixPanel_I2S_DMA *dma_display = nullptr;

void setup() {
  Serial.begin(115200);
  Serial.println("Adafruit AHT10/AHT20 demo!");

  if (!aht.begin()) {
    Serial.println("Could not find AHT? Check wiring");
    while (1)
      delay(10);
  }
  Serial.println("AHT10 or AHT20 found");
  HUB75_I2S_CFG::i2s_pins _pins = {
    R1_PIN, G1_PIN, B1_PIN,
    R2_PIN, G2_PIN, B2_PIN,
    A_PIN, B_PIN, C_PIN, D_PIN, E_PIN,
    LAT_PIN, OE_PIN, CLK_PIN
  };

  HUB75_I2S_CFG mxconfig(
    PANEL_RES_X,
    PANEL_RES_Y,
    PANEL_CHAIN,
    _pins
  );

  // Helps prevent ghosting on many Waveshare panels
  mxconfig.clkphase = false;

  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  if (!dma_display->begin()) {
    Serial.println("Matrix DMA initialization failed!");
    while (true);
  }

  // Keep brightness moderate (0-255) during initial testing
  dma_display->setBrightness8(64);
  dma_display->clearScreen();
}

void loop() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity,
               &temp); // populate temp and humidity objects with fresh data

  Serial.print("Humidity: ");
  Serial.print(humidity.relative_humidity);
  Serial.println("% rH");

  delay(2000);
  // 4. Test Text & Border
  dma_display->fillScreen(0);
  dma_display->drawRect(0, 0, PANEL_RES_X, PANEL_RES_Y, dma_display->color565(255, 255, 255));
  dma_display->setTextSize(2);
  dma_display->setTextColor(dma_display->color565(0, 255, 255));
  dma_display->setCursor(4, 8);
  dma_display->print((int)round((temp.temperature * 9.0 / 5.0) + 32.0)); // Convert to Fahrenheit
  dma_display->print(" F");
  delay(2000);
  dma_display->fillScreen(0);
   dma_display->setCursor(8, 16);
  dma_display->drawRGBBitmap(4, 8, snowflake, 32, 32);
}

