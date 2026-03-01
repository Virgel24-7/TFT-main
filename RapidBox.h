#ifndef RAPID_BOX_H
#define RAPID_BOX_H

#include <Arduino.h>
#include <Adafruit_ST7789.h>
#include <XPT2046_Touchscreen.h>

extern Adafruit_ST7789 tft;
extern XPT2046_Touchscreen ts;
extern SPISettings tsSPISettings;

#include <SPI.h>
#include "TftRectangle.h"
#include "TftSolidRect.h"
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
#define SPIKE 0   //Generate random number from 0 to 9, and if SPIKE, then platformbox is spike, first generated is 1 so SPIKE should not be 1
#define MSPERFRAME 10

#define BACKGROUNDLIGHT ST77XX_CYAN
#define BACKGROUNDDARK 0x867F
#define PLAYERCOLOR ST77XX_RED

// --- Screen Dimensions ---
#define TFT_WIDTH 240
#define TFT_HEIGHT 320

class RapidBox {
  protected:
    //Internal functions
    bool isTouched(int16_t& x, int16_t& y);
    void showHome();
    void showGameOver(int16_t score);

    //Internal GUI
    TftRectangle exitbtn;
    TftRectangle restartbtn;
    TftRectangle leftbtn;
    TftRectangle rightbtn;
    TftRectangle scoreboard;

    //Game specific variables
    bool isInverted = false;
    const int16_t minX = 20;
    const int16_t maxX = 220;
    const int16_t meanX = (maxX + minX)/2;
    TftSolidRect player;
    const int playerSize = 15;
    const int platformWidth = 70;
    const int platformHeight = 8;
    const int maxNumberOfPlatforms = 15;
    const int gapBetweenPlatforms[4] = {60, 70, 90, 120};    //Repeat some sizes for higher probability
    const int fieldBounds[4] = {-100, 269, 0, TFT_WIDTH};
    const int playerDeadZoneYtop = -30;
    const int playerDeadZoneYbottom = fieldBounds[1] - platformHeight - 2;
    const int platformDeadZoneY = -50;
    const int16_t playerSpawnY = 50;
    const int16_t platformSpawnY = fieldBounds[1] - platformHeight - 1;
    int16_t platformBounds[4] = {-100, fieldBounds[1], -50, TFT_WIDTH + 50};
    int16_t playerBounds[4] = { -100, fieldBounds[1] - platformHeight - 2, 0, TFT_WIDTH - 1};

  public:
    void startGame();
};

#endif