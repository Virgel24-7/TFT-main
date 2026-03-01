#include "RapidBox.h"

class Platform {
  public:
    void init(int midx, int topy, int type, int platformWidth, int platformHeight, int16_t platformBounds[4]) {
      int16_t color = type == SPIKE? ST77XX_RED: ST77XX_GREEN;
      platformbox.init(tft, midx - platformWidth/2, topy, platformWidth, platformHeight, color);
      platformbox.setMovable(true);
      platformbox.setCollision(true);
      platformbox.setBounds(platformBounds);
      myType = type;
      myMidx = midx;
      myY0 = topy;
    }

    void move(int16_t myDirection, int16_t pixelSpeed, uint16_t bgColor) {
      platformbox.move(myDirection, pixelSpeed, bgColor);
      myY0 = platformbox.getY0();
    }

    int16_t getMidX() {
      return myMidx;
    }

    int16_t getY0() {
      return myY0;
    }

    int16_t getType() {
      return myType;
    }

    void remove() {
      myY0 = 350;   //Anything more than platformBounds[1] -- down
      platformbox.setMovable(false);
      deleted = true;
    }

    bool isDeleted() {
      return deleted;
    }

    TftSolidRect platformbox;

  protected:
    bool deleted = false;
    int16_t myMidx;
    int16_t myY0;
    int16_t myType;
};

void RapidBox::startGame() {
  while(true) {
    //Reset values
    static long lastRender = 0;
    int16_t BACKGROUND = BACKGROUNDLIGHT;
    const int maxplatformSpeed = 7;
    const int maxplayerSpeedX = 10;
    const int maxplayerSpeedY = 9;
    int platformSpeed = 2;
    int playerSpeedX = platformSpeed + 3;
    int playerSpeedY = platformSpeed + 2;

    bool isGameOver = false;
    int16_t score = 0;
    int nextscorer = 0;
    int lastscorer = -1;

    Platform* platforms = new Platform[maxNumberOfPlatforms];
    int count = 0;
    int idx = 0;

    //Setup the field
    tft.fillScreen(BACKGROUND);
    leftbtn.init(tft, 0, 0, TFT_WIDTH / 2, TFT_HEIGHT, BACKGROUND);
    rightbtn.init(tft, TFT_WIDTH / 2, 0, TFT_WIDTH / 2, TFT_HEIGHT, BACKGROUND);
    exitbtn.init(tft, 0, 0, 50, 20, ST77XX_GREEN);
    exitbtn.addLabel("EXIT", 1, ST77XX_WHITE);

    showHome();
    bool touched = false;
    while(!touched) {
      delay(1);
      int16_t touchx, touchy;
      touched = isTouched(touchx, touchy);

      if(touched && exitbtn.hasLocation(touchx, touchy)) {
        return;
      }
    }

    tft.fillScreen(BACKGROUNDLIGHT);

    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(3);
    tft.fillRect(0, 270, TFT_WIDTH, 50, ST77XX_WHITE);
    tft.setCursor(10, 282);
    tft.print("SCORE:");
    scoreboard.init(tft, 130, 270, TFT_WIDTH / 2, 50, ST77XX_WHITE);
    scoreboard.addLabel(String(score), 3, ST77XX_BLACK);

    int startX = random(minX, maxX);
    player.init(tft, startX, playerSpawnY, playerSize, playerSize, PLAYERCOLOR);
    player.addOutline(2, 1, ST77XX_WHITE);
    player.setCollision(true);
    player.setMovable(true);
    player.setBounds(playerBounds);

    while (!isGameOver) {
      if(millis() - lastRender < MSPERFRAME) continue;

      lastRender = millis();
      if(count == 0) {
        Platform z;
        z.init(startX, platformSpawnY, 1, platformWidth, platformHeight, platformBounds);
        platforms[idx] = z;
        idx++;
        if (idx >= maxNumberOfPlatforms) idx = 0;
        if (count < maxNumberOfPlatforms) count++;
      }
      else {
        int previdx = idx > 0? idx - 1: maxNumberOfPlatforms - 1;
        int randomgap = random(0, ARRAY_SIZE(gapBetweenPlatforms));
        if(platformSpawnY - platforms[previdx].getY0() >= gapBetweenPlatforms[randomgap]) {
          Platform z;
          int randomX = platforms[previdx].getMidX() > meanX? random(minX, meanX) : random(meanX, maxX + 1);
          //int randomX = random(minX, maxX + 1);
          int randomtype = platforms[previdx].getType() != SPIKE? random(0,10): SPIKE + 1;
          z.init(randomX, platformSpawnY, randomtype, platformWidth, platformHeight, platformBounds);
          platforms[idx] = z;
          idx++;
          if (idx >= maxNumberOfPlatforms) idx = 0;
          if (count < maxNumberOfPlatforms) count++;
        }
      }

      //Let player move DOWN till it hits platformbox or moved down by playerSpeedY
      int tempSpeedDown = player.willCollideObjectAt(platforms[nextscorer].platformbox, playerSpeedY, DOWN);
      player.move(DOWN, tempSpeedDown, BACKGROUND);
      if(count > nextscorer && player.getYn() > platforms[nextscorer].getY0()) {
        //Score!
        if(lastscorer != nextscorer) {
          lastscorer = nextscorer;
          score++;
          nextscorer++;
          if(nextscorer >= maxNumberOfPlatforms) nextscorer = 0;
          scoreboard.changeLabelText(String(score));
          if(score % 30 == 0) {
            if(platformSpeed < maxplatformSpeed) platformSpeed++;
            if(playerSpeedX < maxplayerSpeedX) playerSpeedX++;
            if(playerSpeedY < maxplayerSpeedY) playerSpeedY++;
          }
        }
      }
      if(player.getYn() >= playerDeadZoneYbottom) {
        isGameOver = true;
      }

      if (count > 0 && !isGameOver) {
        for (int i = 0; i < maxNumberOfPlatforms; i++) {
          if (i < count && !platforms[i].isDeleted()) {
            if(i == nextscorer && 
            (platforms[i].platformbox.willCollideObjectAt(player, platformSpeed, UP) == 0)) {
              player.move(UP, platformSpeed, BACKGROUND);
              if(player.getYn() <= playerDeadZoneYtop || platforms[i].getType() == SPIKE) {
                isGameOver = true;
                break;
              }
            }
            platforms[i].move(UP, platformSpeed, BACKGROUND);
            if(platforms[i].platformbox.getYn() <= platformDeadZoneY) {
              platforms[i].remove();
            }
          }
        }
      }

      if(isGameOver) {
        showGameOver(score);

        bool touched = false;
        while(!touched) {
          delay(1);
          int16_t touchx, touchy;
          touched = isTouched(touchx, touchy);

          if(restartbtn.hasLocation(touchx, touchy)) break;
          else if(exitbtn.hasLocation(touchx, touchy)) return;
        }

        delete[] platforms;
        delay(1);
        break;
      }

      int16_t touchx, touchy;
      bool touched = isTouched(touchx, touchy);

      if (touched && !isGameOver) {
        int16_t tempdir = NONE;
        if (leftbtn.hasLocation(touchx, touchy)) {
          tempdir = LEFT;
        } else if (rightbtn.hasLocation(touchx, touchy)) {
          tempdir = RIGHT;
        }

        int tempSpeedx = playerSpeedX;
        if(nextscorer == 0)
          player.moveCircular(tempdir, playerSpeedX, BACKGROUND);
        else {
          tempSpeedx =  player.willCollideObjectAt(platforms[nextscorer - 1].platformbox, playerSpeedX, LEFT);
          player.moveCircular(tempdir, tempSpeedx, BACKGROUND);
        }
      }
    }
  }
}

bool RapidBox::isTouched(int16_t& x, int16_t& y) {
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

void RapidBox::showHome() {
  tft.drawRect(119, 0, 2, TFT_HEIGHT, ST77XX_BLACK);

  //tft.fillRect(50, 30, 140, 90, ST77XX_ORANGE);
  TftRectangle rapidtext;
  rapidtext.init(tft, 50, 30, 140, 50, ST77XX_ORANGE);
  rapidtext.addLabel("Rapid", 3, ST77XX_WHITE);
  TftRectangle box;
  box.init(tft, 50, 70, 140, 50, ST77XX_ORANGE);
  box.addLabel("BOX", 4, ST77XX_BLACK);
  box.addOutline(1, 5, ST77XX_WHITE);

  tft.setTextColor(ST77XX_BLACK);
  tft.setCursor(18, 190);
  tft.setTextSize(1);
  tft.print("Press left side    Press right side");
  tft.setCursor(22, 210);
  tft.print("to move left        to move right");

  tft.fillRect(0, 270, TFT_WIDTH, 50, ST77XX_WHITE);
  tft.setCursor(10, 275);
  tft.print("Don't go too high, nor too low");
  tft.setCursor(10, 295);
  tft.print("Hint: You can teleport to other side");
}

void RapidBox::showGameOver(int16_t score) {
  isInverted = false;
  tft.invertDisplay(isInverted);
  tft.fillScreen(ST77XX_RED);
  TftRectangle over;
  over.init(tft, 0, 20, TFT_WIDTH, 40, ST77XX_RED);
  over.addLabel("GAME OVER", 3, ST77XX_BLACK);
  TftRectangle scoretext;
  scoretext.init(tft, 0, 50, TFT_WIDTH, 40, ST77XX_RED);
  scoretext.addLabel("Score: " + String(score), 3, ST77XX_BLACK);

  restartbtn.init(tft, 45, 150, 150, 70, ST77XX_WHITE);
  restartbtn.addLabel("RESTART", 2, ST77XX_BLACK);

  exitbtn.init(tft, 45, 230, 150, 70, ST77XX_WHITE);
  exitbtn.addLabel("EXIT", 2, ST77XX_BLACK);
}
