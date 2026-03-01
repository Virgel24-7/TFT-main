#ifndef GAME_OF_TAG_H
#define GAME_OF_TAG_H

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

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
#define TAGMSPERFRAME 2
#define REDUCE_FIELD_EVERY  10000  //10 seconds
#define SCORE_EVERY 500
#define FIELDCOLOR ST77XX_GREEN
#define OUTSIDECOLOR ST77XX_WHITE

// --- Screen Dimensions ---
#define TFT_WIDTH 240
#define TFT_HEIGHT 320

class GameOfTag {
  protected:
    //Internal Functions
    void showGameOver(int16_t score);
    void putEntityWithinBound(TftRectEntity &entity, int16_t bounds[4], uint16_t originalBgColor);
    void reduceField(int16_t nOfPixels);
    void setField();
    void resetFieldBounds();
    void updateScoreboard(int16_t newscore);
    void createScoreboard(int16_t score);
    bool isTouched(int16_t& x, int16_t& y);
    int16_t createEnemy(int16_t enemyCount, int16_t playerx, int16_t playery);

    //Internal GUI
    TftRectangle restartbtn;
    TftRectangle exitbtn;
    TftRectangle scoreboard;
    TftRectangle field;

    TftRectEntity tagPlayer;

    //Game specific variables
    int16_t playerSize = 15;
    int16_t playerSpeed = 4;
    const int16_t playerbufferwidth = 2; // * tagPlayer width -- buffer width before decision to left or right when moving up or down
    const int16_t playerbufferheight = 2; // * tagPlayer height -- buffer height before decision to up or down when moving left or right
    int16_t fieldBounds[4];
    const int16_t enemybufferwidth = 1;
    const int16_t enemybufferheight = 1;
    int16_t enemySize = 15;
    int16_t enemySpeed = 2;
    const uint16_t colors[3] = {ST77XX_BLUE, ST77XX_YELLOW, ST77XX_CYAN};

  public:
    void startGame();
  
};

#endif