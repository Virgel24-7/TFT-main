#include "Collision.h"

void Collision::startGame() {
  tft.fillScreen(BACKGROUND);

  exitBtn.init(tft, TFT_WIDTH - 50, 0, 50, 20, ST77XX_ORANGE);
  exitBtn.addLabel("EXIT", 2, ST77XX_WHITE);

  player.init(tft, 100, 100, 20, 20, ST77XX_ORANGE);
  player.setCollision(true);
  player.setMovable(true);
  player.initMovement(playerSpeed, bufferwidth, bufferheight, playerBounds);
  player.addFace(LEFT, 1, 3, ST77XX_BLACK);
  box.init(tft, 60, 60, 20, 20, ST77XX_BLUE);
  box.setCollision(true);
  box.setMovable(true);
  box.setBounds(boxBounds);
  box2.init(tft, 60, 90, 20, 20, ST77XX_RED);
  box2.setCollision(true);
  box2.setMovable(true);
  box2.setBounds(boxBounds);
  box3.init(tft, 60, 150, 20, 20, ST77XX_WHITE);
  box3.setCollision(false);
  box3.setMovable(true);
  box3.setBounds(boxBounds);

  while(true) {
    int16_t touchx;
    int16_t touchy;
    bool touched = isTouched(touchx, touchy);
    int16_t playerxmid = 0;
    int16_t playerymid = 0;
    static int16_t upbound, downbound, leftbound, rightbound;

    if(touched) {
      if(exitBtn.hasLocation(touchx, touchy)) {
        return;
      }
      
      int16_t xdistance, ydistance;

      TftSolidRect* obstacle[3];
      obstacle[0] = &box;
      obstacle[1] = &box2;
      obstacle[2] = &box3;

      player.moveAndPushObjects(obstacle, 3, touchx, touchy, BACKGROUND, xdistance, ydistance);
      //player.moveToLocationSafely(touchx, touchy, BACKGROUND, xdistance, ydistance);
    }

    delay(5);
  }
}

bool Collision::isTouched(int16_t& x, int16_t& y) {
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