#include "GameOfTag.h"

class Enemy: public TftRectEntity {
  public:
    Enemy(int16_t fBounds[4]) {
      lastRotate = millis();
      creationTime = millis();
      lastTransition = millis();
      chaseDuration = random(4000, 8000);
      fieldBounds = fBounds;
    }

    void perform(int16_t enemyIndex, TftRectEntity &tagPlayer, TftSolidRect* enemyArr, int16_t numberOfEnemies, bool &gameOver, bool &isChasing) {
      gameOver = false;
      isChasing = false;
      if(millis() - creationTime <= freezeDuration) return;
      
      updateAction(tagPlayer);
      switch(currentAction) {
        case Action::ROTATE: {
          if(prevAction == Action::CHASE) changeFaceColor(ST77XX_BLACK);
          rotateInPlace();
          break;
        }
        case Action::RUN: {
          if(prevAction == Action::CHASE) changeFaceColor(ST77XX_BLACK);
          int16_t facing = getFaceDirection();
          int16_t xloc = getXn();
          int16_t yloc = getYn();
          if(facing == UP) yloc = myBounds[0];
          else if(facing == DOWN) yloc = myBounds[1];
          else if(facing == LEFT) xloc = myBounds[2];
          else if(facing == RIGHT) xloc = myBounds[3];

          int16_t xdistance = 0;
          int16_t ydistance = 0;
          pushToLocation(enemyIndex, xloc, yloc, tagPlayer, enemyArr, numberOfEnemies, xdistance, ydistance);
          if(xdistance == 0 && ydistance == 0) {
            currentAction = Action::ROTATE;
            lastTransition = millis();
          }
          break;
        }
        case Action::CHASE: {
          if(prevAction != Action::CHASE) changeFaceColor(ST77XX_RED);
          int16_t xdistance = 0;
          int16_t ydistance = 0;
          pushToLocation(enemyIndex, tagPlayer.getMidx(), tagPlayer.getMidy(), tagPlayer, enemyArr, numberOfEnemies, xdistance, ydistance);
          isChasing = true;
          break;
        }
        case Action::REST: {
          if(prevAction == Action::CHASE) changeFaceColor(ST77XX_BLACK);
          translate(FIELDCOLOR, myX0, myY0);
        }
      }

      if(overlapsObject(tagPlayer)) {
        gameOver = true;
      }

      if(prevAction != currentAction) {
        prevAction = currentAction;
      }
    }

    void printAction(int idx) {
      Serial.print("Enemy #" + String(idx));
      switch(currentAction) {
        case Action::RUN: Serial.println("-RUNNING"); break;
        case Action::ROTATE: Serial.println("-ROTATING"); break;
        case Action::CHASE: Serial.println("-CHASING"); break;
      }
    }

    void rotateInPlace() {
      if(millis() - lastRotate >= rotateInterval) {
        lastRotate = millis();
        rotateFace(1, CLOCKWISE);
      }
    }

    void pushToLocation(int16_t idx, int16_t xloc, int16_t yloc, TftSolidRect& tagPlayer, TftSolidRect* enemyArr, int16_t numberOfEnemies, int16_t &pxdistance, int16_t &pydistance) {
      int16_t xdistance = 0;
      int16_t ydistance = 0;
      TftSolidRect* tempEnemies[numberOfEnemies - 1];
      int16_t tempidx = 0;
      for(int16_t j = 0; j < numberOfEnemies; j++) {
        if(j != idx) tempEnemies[tempidx++] = &enemyArr[j];
      }

      moveAndPushObjects(tempEnemies, numberOfEnemies - 1, xloc, yloc, FIELDCOLOR, xdistance, ydistance);
      //moveToLocationSafely(xloc, yloc, FIELDCOLOR, xdistance, ydistance);
      pxdistance = xdistance;
      pydistance = ydistance;
    }

  private:
    void updateAction(TftRectEntity &tagPlayer) {
      bool canSeePlayer = canSeeObject(tagPlayer, visionDistance, visionBufferWidth, visionBufferHeight);
      if(currentAction == Action::RUN || currentAction == Action::ROTATE) {
        if (objectWithinRadius(tagPlayer, (fieldBounds[3] - fieldBounds[2])/6) || canSeePlayer) {
          currentAction = Action::CHASE;
        }
        else if(currentAction == Action::ROTATE && millis() - lastTransition <= rotateDuration)
          currentAction = Action::ROTATE;
        else
          currentAction = Action::RUN;
      }
      else if(currentAction == Action::CHASE && millis() - lastTransition >= chaseDuration) {
        currentAction = Action::REST;
      }
      else if(currentAction == Action::REST && millis() - lastTransition >= restDuration) {
        currentAction = Action::ROTATE;
      }

      if(prevAction != currentAction) lastTransition = millis();
    }

    enum class Action {ROTATE, RUN, CHASE, REST};
    Action currentAction = Action::ROTATE;
    Action prevAction = Action::ROTATE;
    int16_t* fieldBounds;
    const int16_t visionBufferWidth = 1;
    const int16_t visionBufferHeight = 1;
    const int16_t visionDistance = 150;
    long lastRotate = 0;
    long creationTime = 0;
    long lastTransition = 0;
    const long freezeDuration = 1000;
    const long rotateInterval = 100;
    const long rotateDuration = 500;
    long chaseDuration = 5000;
    const long restDuration = 1000;
};

int16_t enemyCount = 0;
const int16_t maxEnemyCount = 5;
Enemy* enemies[maxEnemyCount];

void GameOfTag::startGame() {
  while(true) {
    //Reset values
    for (int i = 0; i < enemyCount; i++) {
      delete enemies[i];
      enemies[i] = nullptr;
    }
    enemyCount = 0;

    bool isGameOver = false;
    int16_t score = 0;
    int16_t scoremod = 0;
    const int16_t modscorevalue = 30;
    long lastRender = 0;
    long lastReduceField = millis();
    long lastScoreTime = millis();
    int16_t reduceFieldCounter = 0;
    const int16_t maxReduceCount = 5;
    const int16_t reduceFieldSize = 10;

    tft.fillScreen(OUTSIDECOLOR);
    createScoreboard(score);
    resetFieldBounds();
    setField();

    tagPlayer.init(tft, fieldBounds[2], fieldBounds[0], playerSize, playerSize, ST77XX_ORANGE);
    tagPlayer.initMovement(playerSpeed, playerbufferwidth, playerbufferheight, fieldBounds);
    tagPlayer.setCollision(true);
    tagPlayer.setMovable(true);
    tagPlayer.addFace(LEFT, 1, 3, ST77XX_BLACK);
    enemyCount = createEnemy(enemyCount, tagPlayer.getMidx(), tagPlayer.getMidy());
    enemyCount = createEnemy(enemyCount, tagPlayer.getMidx(), tagPlayer.getMidy());

    while(!isGameOver) {
      if(millis() - lastRender < TAGMSPERFRAME) {
        continue;
      }
      delay(1);
      lastRender = millis();

      if(millis() - lastReduceField >= REDUCE_FIELD_EVERY && reduceFieldCounter < maxReduceCount) {
        lastReduceField = millis();
        reduceField(reduceFieldSize);
        reduceFieldCounter++;
      }

      int16_t touchx;
      int16_t touchy;
      bool touched = isTouched(touchx, touchy);
      int16_t chaseCounter = 0;

      for(int i = 0; i < enemyCount; i++) {
        bool chasing;
        enemies[i]->perform(i, tagPlayer, (TftSolidRect*)enemies, enemyCount, isGameOver, chasing);
        //enemies[i]->printAction(i);
        if(isGameOver) break;
        if(chasing) chaseCounter++;
      }

      if(chaseCounter > 0 && millis() - lastScoreTime >= SCORE_EVERY) {
        lastScoreTime = millis();
        score+=chaseCounter;
        scoremod+=chaseCounter;
        updateScoreboard(score);
      }

      if(scoremod >= modscorevalue && enemyCount < maxEnemyCount) {
        scoremod = score%modscorevalue;
        enemyCount = createEnemy(enemyCount, tagPlayer.getMidx(), tagPlayer.getMidy());
      }

      if(isGameOver) {
        tft.fillScreen(ST77XX_RED);
        resetFieldBounds();
        showGameOver(score);

        while (1) {
          int16_t touchx, touchy;
          bool touched = isTouched(touchx, touchy);

          if(restartbtn.hasLocation(touchx, touchy)) {
            break;
          }
          else if(exitbtn.hasLocation(touchx, touchy)) {
            return;
          }
          delay(1);
        }

        break;
      }

      if(touched) {
        Serial.println(touchx);
        Serial.println(touchy);
        int16_t xdistance, ydistance;

        tagPlayer.moveToLocationSafely(touchx, touchy, FIELDCOLOR, xdistance, ydistance);
      }
    }
  }
}

int16_t GameOfTag::createEnemy(int16_t enemyCount, int16_t playerx, int16_t playery) {
  static int16_t colidx = 0;
  int16_t myx = playerx;
  int16_t myy = playery;

  while(abs(myx - playerx) < (fieldBounds[3] - fieldBounds[2])/6) myx = random(fieldBounds[2] + enemySize, fieldBounds[3] - enemySize);
  while(abs(myy - playery) < (fieldBounds[1] - fieldBounds[0])/6) myy = random(fieldBounds[0] + enemySize, fieldBounds[1] - enemySize);

  Enemy* newEnemy = new Enemy(fieldBounds);

  newEnemy->init(tft, myx - enemySize/2, myy - enemySize/2, enemySize, enemySize, colors[colidx]);
  newEnemy->initMovement(enemySpeed, enemybufferwidth, enemybufferheight, fieldBounds);
  newEnemy->setCollision(true);
  newEnemy->setMovable(true);
  newEnemy->addFace(DOWN, 1, 3, ST77XX_BLACK);

  enemies[enemyCount] = newEnemy;
  enemyCount++;
  colidx++;
  if(colidx >= ARRAY_SIZE(colors)) colidx = 0;

  return enemyCount;
}

bool GameOfTag::isTouched(int16_t& x, int16_t& y) {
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

void GameOfTag::createScoreboard(int16_t score) {
  tft.fillRect(0, 0, TFT_WIDTH, 50, ST77XX_CYAN);
  tft.setTextColor(ST77XX_BLACK);
  tft.setTextSize(3);
  tft.setCursor(10, 15);
  tft.print("SCORE:");
  scoreboard.init(tft, 130, 0, TFT_WIDTH / 2, 50, ST77XX_CYAN);
  scoreboard.addLabel(String(score), 3, ST77XX_BLACK);
}

void GameOfTag::GameOfTag::updateScoreboard(int16_t newscore) {
  scoreboard.changeLabelText(String(newscore));
}

void GameOfTag::resetFieldBounds() {
  const int16_t ofb[4] = {60, TFT_HEIGHT - 11, 10, TFT_WIDTH - 11};
  fieldBounds[0] = ofb[0];
  fieldBounds[1] = ofb[1];
  fieldBounds[2] = ofb[2];
  fieldBounds[3] = ofb[3];
}

void GameOfTag::setField() {
  field.init(tft, fieldBounds[2], fieldBounds[0], fieldBounds[3] - fieldBounds[2] + 1, fieldBounds[1] - fieldBounds[0] + 1, FIELDCOLOR);
}

void GameOfTag::reduceField(int16_t nOfPixels) {
  fieldBounds[0] += nOfPixels;
  fieldBounds[1] -= nOfPixels;
  fieldBounds[2] += nOfPixels;
  fieldBounds[3] -= nOfPixels;
  putEntityWithinBound(tagPlayer, fieldBounds, FIELDCOLOR);
  tagPlayer.setBounds(fieldBounds);
  for(int16_t i = 0; i < enemyCount; i++) {
    putEntityWithinBound(*enemies[i], fieldBounds, FIELDCOLOR);
    enemies[i]->setBounds(fieldBounds);
  }

  field.clipAllSides(nOfPixels, OUTSIDECOLOR);
}

void GameOfTag::putEntityWithinBound(TftRectEntity &entity, int16_t bounds[4], uint16_t originalBgColor) {
  bool withinup, withindown, withinleft, withinright;
  if(!entity.withinBounds(bounds, withinup, withindown, withinleft, withinright)) {
    int16_t newX0 = entity.getX0();
    int16_t newY0 = entity.getY0();
    if(!withinup) newY0 = fieldBounds[0];
    else if(!withindown) newY0 = fieldBounds[1] - entity.getHeight() + 1;
    if(!withinleft) newX0 = fieldBounds[2];
    else if(!withinright) newX0 = fieldBounds[3] - entity.getWidth() + 1;

    entity.translate(originalBgColor, newX0, newY0);
  }
}

void GameOfTag::showGameOver(int16_t score) {
  tft.invertDisplay(false);
  tft.fillScreen(ST77XX_RED);
  TftRectangle over;
  over.init(tft, 0, 20, TFT_WIDTH, 40, ST77XX_RED);
  over.addLabel("GAME OVER", 3, ST77XX_BLACK);
  TftRectangle scoretext;
  scoretext.init(tft, 0, 50, TFT_WIDTH, 40, ST77XX_RED);
  scoretext.addLabel("Score: " + String(score), 3, ST77XX_BLACK);

  restartbtn.init(tft, 45, 150, 150, 50, ST77XX_WHITE);
  restartbtn.addLabel("RESTART", 2, ST77XX_BLACK);
  exitbtn.init(tft, 45, 210, 150, 50, ST77XX_WHITE);
  exitbtn.addLabel("EXIT GAME", 2, ST77XX_BLACK);
}
