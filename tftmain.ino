#include <SPI.h>
#include <XPT2046_Touchscreen.h>
#include "TftRectangle.h"
#include "RapidBox.h"
#include "GameOfTag.h"
#include "Collision.h"
#include "DrawingApp.h"

//Game objects
RapidBox RapidBoxGame;
GameOfTag GameOfTagGame;
Collision CollisionGame;
DrawingApp DrawingAppApp;

// --- Display Pins ---
#define TFT_CS   D2   // GPIO4
#define TFT_DC   D1   // GPIO5
#define TFT_RST  D0   // GPIO16

// --- Touchscreen Pins ---
#define TS_CS    D8   // GPIO15
#define TS_IRQ   -1   // Not used in this example

// --- Screen Dimensions ---
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// --- SPI Settings for Touch ---
#define TS_SPI_SPEED 2000000  // 2 MHz (safe for XPT2046)
SPISettings tsSPISettings(TS_SPI_SPEED, MSBFIRST, SPI_MODE0);

Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
XPT2046_Touchscreen ts(TS_CS, TS_IRQ);

void setup() {
  Serial.begin(115200);
  Serial.println("Running program...");

  SPI.begin();

  tft.init(TFT_WIDTH, TFT_HEIGHT);
  tft.setRotation(0);
  tft.invertDisplay(false);
  tft.fillScreen(ST77XX_BLACK);

  // Initialize touchscreen
  ts.begin();
  ts.setRotation(0);  // Match display rotation
}

TftRectangle game1btn;
TftRectangle game2btn;
TftRectangle game3btn;
TftRectangle game4btn;

void loop() {
  tft.fillScreen(ST77XX_BLACK);
  showMenu();

  while(1) {
    int16_t touchx;
    int16_t touchy;
    bool touched = isTouched(touchx, touchy);

    if(touched) {
      if(game1btn.hasLocation(touchx, touchy)) {
        RapidBoxGame.startGame();
        break;
      }
      else if(game2btn.hasLocation(touchx, touchy)) {
        GameOfTagGame.startGame();
        break;
      }
      else if(game3btn.hasLocation(touchx, touchy)) {
        CollisionGame.startGame();
        break;
      }
      else if(game4btn.hasLocation(touchx, touchy)) {
        DrawingAppApp.startApp();
        break;
      }
    }

    delay(1);
  }
}

void showMenu() {
  game1btn.init(tft, 20, 20, TFT_WIDTH - 40, 50, ST77XX_ORANGE);
  game1btn.addLabel("Rapid Box", 2, ST77XX_WHITE);

  game2btn.init(tft, 20, 90, TFT_WIDTH - 40, 50, ST77XX_ORANGE);
  game2btn.addLabel("Criminal Escape", 2, ST77XX_WHITE);

  game3btn.init(tft, 20, 160, TFT_WIDTH - 40, 50, ST77XX_ORANGE);
  game3btn.addLabel("Collision Test", 2, ST77XX_WHITE);

  game4btn.init(tft, 20, 230, TFT_WIDTH - 40, 50, ST77XX_ORANGE);
  game4btn.addLabel("LCD Drawing App", 2, ST77XX_WHITE);
}

bool isTouched(int16_t& x, int16_t& y) {
  SPI.beginTransaction(tsSPISettings);
  TS_Point p;
  bool touched = ts.touched();
  if (touched) {
    p = ts.getPoint();

    // Map raw to screen coordinates
    // Adjust raw range for your specific touch panel
    // Invert axes: low -> high becomes high -> low
    x = map(p.x, 3800, 200, 0, TFT_WIDTH);   // Inverted X
    y = map(p.y, 3800, 200, 0, TFT_HEIGHT);  // Inverted Y

    x = constrain(x, 0, TFT_WIDTH - 1);
    y = constrain(y, 0, TFT_HEIGHT - 1);
  }
  SPI.endTransaction();

  return touched;
}
