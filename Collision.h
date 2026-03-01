#ifndef COLLISION_H
#define COLLISION_H

#include <Arduino.h>
#include <Adafruit_ST7789.h>
#include <XPT2046_Touchscreen.h>

extern Adafruit_ST7789 tft;
extern XPT2046_Touchscreen ts;
extern SPISettings tsSPISettings;

#include <SPI.h>
#include "TftRectangle.h"
#include "TftSolidRect.h"
#include "TftRectEntity.h"

#define BACKGROUND ST77XX_GREEN

// --- Screen Dimensions ---
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

class Collision {
  protected:
    //Internal Function
    bool isTouched(int16_t& x, int16_t& y);

    TftRectangle exitBtn;
    TftRectEntity player;
    TftSolidRect box, box2, box3;
    int16_t playerSpeed = 2;
    const int16_t bufferwidth = 2; // * player width -- buffer width before decision to left or right when moving up or down
    const int16_t bufferheight = 2; // * player height -- buffer height before decision to up or down when moving left or right

    int16_t playerBounds[4] = {20, TFT_HEIGHT, 0, TFT_WIDTH};
    int16_t boxBounds[4] = {50, TFT_HEIGHT - 50, 50, TFT_WIDTH - 50};

  public:
    void startGame();
};

#endif