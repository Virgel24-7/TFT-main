#include "TftSolidRect.h"

void TftSolidRect::setBounds(int16_t newBounds[]) {
  for (int16_t i = 0; i < 4; i++) {
    myBounds[i] = newBounds[i];
  }
}

const int16_t* TftSolidRect::getBounds() const {
  return myBounds;
}

int16_t TftSolidRect::move(int16_t myDirection, int16_t pixelSpeed, uint16_t bgColor) {
  if(!isMovable) return 0;
  if(myY0 < myBounds[0] || myYn > myBounds[1]) return 0;
  if(myX0 < myBounds[2] || myXn > myBounds[3]) return 0;
  if(pixelSpeed == 0) return 0;
  if(myDirection == NONE) return 0;

  int16_t tempX0 = myX0;
  int16_t tempY0 = myY0;
  const int16_t dspeed = pixelSpeed;
  int16_t distanceMoved = 0;

  switch (myDirection) {
    case UP:
      //Serial.println("up");
      if(myBounds[0] < 0) myY0 = myY0 - pixelSpeed;
      else myY0 = constrain(myY0 - pixelSpeed, myBounds[0], tft->height());

      distanceMoved = tempY0 - myY0;
      tft->fillRect(myX0, myY0+myHeight, myWidth, distanceMoved, bgColor);
      tft->fillRect(myX0, myY0, myWidth, distanceMoved, myColor);
      break;
    case DOWN: 
      //Serial.println("down");
      if(myBounds[1] < 0) myY0 = myY0 + pixelSpeed;
      else myY0 = constrain(myY0 + pixelSpeed, 0, myBounds[1] - myHeight + 1);

      distanceMoved = myY0 - tempY0;
      tft->fillRect(myX0, myY0-distanceMoved, myWidth, distanceMoved, bgColor);
      tft->fillRect(myX0, myY0 + myHeight - distanceMoved, myWidth, distanceMoved, myColor);
      break;
    case LEFT: 
      //Serial.println("left");
      if(myBounds[2] < 0) myX0 = myX0 - pixelSpeed;
      else myX0 = constrain(myX0 - pixelSpeed, myBounds[2], tft->width());
      
      distanceMoved = tempX0 - myX0;
      tft->fillRect(myX0+myWidth, myY0, distanceMoved, myHeight, bgColor);
      tft->fillRect(myX0, myY0, distanceMoved, myHeight, myColor);
      break;
    case RIGHT: 
      //Serial.println("right");
      if(myBounds[3] < 0) myX0 = myX0 + pixelSpeed;
      else myX0 = constrain(myX0 + pixelSpeed, 0, myBounds[3] - myWidth + 1);

      distanceMoved = myX0 - tempX0;
      tft->fillRect(myX0-distanceMoved, myY0, distanceMoved, myHeight, bgColor);
      tft->fillRect(myX0 + myWidth - distanceMoved, myY0, distanceMoved, myHeight, myColor);
      break;
    default:
      distanceMoved = 0;
  }

  myXn = myX0 + myWidth - 1;
  myYn = myY0 + myHeight - 1;

  if(distanceMoved > 0) {
    myFaceDirection = myDirection;
    restoreDesign();
  }

  return distanceMoved;
}

int16_t TftSolidRect::pushObjects(TftSolidRect* objectArr[], int16_t numOfObjects, int16_t direction, int16_t speed, uint16_t bgColor) {
  if (speed == 0) return 0;

  int16_t minSafeSpeed = speed;
  int16_t maxObjectSpeed = 0;

  for(int16_t i = 0; i < numOfObjects; i++) {
    if(objectArr[i] == this) continue;

    const int16_t* objectBounds = objectArr[i]->getBounds();

    int16_t safeSpeed = willCollideObjectAt(*objectArr[i], speed, direction);

    if(minSafeSpeed > safeSpeed) minSafeSpeed = safeSpeed;

    if(safeSpeed < speed) {
      int16_t objectmoved = objectArr[i]->pushObjects(objectArr, numOfObjects, direction, speed - safeSpeed, bgColor);
      if(objectmoved <= 0) return 0;
      if(objectmoved > maxObjectSpeed) maxObjectSpeed = objectmoved;
    }
  }

  int16_t myMove = move(direction, minSafeSpeed + maxObjectSpeed, bgColor);

  return myMove;
}

bool TftSolidRect::moveCircular(int16_t myDirection, int16_t pixelSpeed, uint16_t bgColor) {
  if(!isMovable) return false;
  if(pixelSpeed == 0) return false;
  if(myDirection == NONE) return false;

  int16_t tempX0 = myX0;
  int16_t tempY0 = myY0;
  const int16_t dspeed = pixelSpeed;

  switch (myDirection) {
    case UP:
      //Serial.println("up");
      if(myBounds[0] < 0) myY0 = myY0 - pixelSpeed;
      else if(myY0 - pixelSpeed < myBounds[0]) {
        int16_t prevY0 = myY0;
        myY0 = myBounds[1] - myHeight + 1;
        tft->fillRect(myX0, prevY0, myWidth, myHeight, bgColor);
        tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
        break;
      }
      else myY0 = myY0 - pixelSpeed;

      tft->fillRect(myX0, myY0+myHeight, myWidth, pixelSpeed, bgColor);
      tft->fillRect(myX0, myY0, myWidth, pixelSpeed, myColor);
      break;
    case DOWN: 
      //Serial.println("down");
      if(myBounds[1] < 0) myY0 = myY0 + pixelSpeed;
      else if(myYn + pixelSpeed > myBounds[1]) {
        int16_t prevY0 = myY0;
        myY0 = myBounds[0];

        tft->fillRect(myX0, prevY0, myWidth, myHeight, bgColor);
        tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
        break;
      }
      else myY0 = myY0 + pixelSpeed;

      tft->fillRect(myX0, myY0-pixelSpeed, myWidth, pixelSpeed, bgColor);
      tft->fillRect(myX0, myY0 + myHeight - pixelSpeed, myWidth, pixelSpeed, myColor);
      break;
    case LEFT: 
      //Serial.println("left");
      if(myBounds[2] < 0) myX0 = myX0 - pixelSpeed;
      else if(myX0 - pixelSpeed < myBounds[2]) {
        int16_t prevX0 = myX0;
        myX0 = myBounds[3] - myWidth + 1;

        tft->fillRect(prevX0, myY0, myWidth, myHeight, bgColor);
        tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
        break;
      }
      else myX0 = myX0 - pixelSpeed;

      tft->fillRect(myX0+myWidth, myY0, pixelSpeed, myHeight, bgColor);
      tft->fillRect(myX0, myY0, pixelSpeed, myHeight, myColor);
      break;
    case RIGHT: 
      //Serial.println("right");
      if(myBounds[3] < 0) myX0 = myX0 + pixelSpeed;
      else if(myXn + pixelSpeed > myBounds[3]) {
        int16_t prevX0 = myX0;
        myX0 = myBounds[2];

        tft->fillRect(prevX0, myY0, myWidth, myHeight, bgColor);
        tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
        break;
      }
      else myX0 = myX0 + pixelSpeed;

      tft->fillRect(myX0-pixelSpeed, myY0, pixelSpeed, myHeight, bgColor);
      tft->fillRect(myX0 + myWidth - pixelSpeed, myY0, pixelSpeed, myHeight, myColor);
      break;
    default:
      return false;
  }

  myXn = myX0 + myWidth - 1;
  myYn = myY0 + myHeight - 1;

  if(tempX0 == myX0 && tempY0 == myY0) {
    return false;
  }

  myFaceDirection = myDirection;
  restoreDesign();
  return true;
}

bool TftSolidRect::amICollisionObject() {
  return isCollisionObject;
}

void TftSolidRect::setCollision(bool state) {
  isCollisionObject = state;
}

bool TftSolidRect::amIMovable() {
  return isMovable;
}

void TftSolidRect::setMovable(bool state) {
  isMovable = state;
}

//Returns pixelSpeed if no limit, else return number of pixels between (0 means in-contact)
int16_t TftSolidRect::willCollideObjectAt(TftSolidRect &object, int16_t pixelSpeed, int16_t myDirection) {
  if(!isCollisionObject) return pixelSpeed;
  if(!object.amICollisionObject()) return pixelSpeed;
  if(myDirection == NONE) return pixelSpeed;
  if(pixelSpeed == 0) return 0;

  int16_t distance = 0;
  int16_t objectWidth = object.getWidth();
  int16_t objectHeight = object.getHeight();

  //Check the resulting perimeter after moving
  if(myDirection == UP || myDirection == DOWN) {
    int16_t yspace = 0;
    if(myDirection == UP) yspace = myY0 - object.getYn() - 1;
    else yspace = object.getY0() - myYn - 1;

    if(yspace >= pixelSpeed || yspace < 0 - myHeight) distance = pixelSpeed;    //Safe to move
    else {
      distance = pixelSpeed;
      if(objectWidth > myWidth) {
        if(object.hasLocation(myX0, object.getY0()) || object.hasLocation(myXn, object.getY0())){
          distance = yspace;
        }
      }
      else {
        if(hasLocation(object.getX0(), myY0) || hasLocation(object.getXn(), myY0)) {
          distance = yspace;
        }
      }
    }
  }
  else if(myDirection == LEFT || myDirection == RIGHT) {
    int16_t xspace = 0;
    if(myDirection == LEFT) xspace = myX0 - object.getXn() - 1;
    else xspace = object.getX0() - myXn - 1;

    if(xspace >= pixelSpeed || xspace < 0 - myWidth) distance = pixelSpeed;    //Safe to move
    else {
      distance = pixelSpeed;
      if(objectHeight > myHeight) {
        if(object.hasLocation(object.getX0(), myY0) || object.hasLocation(object.getX0(), myYn)) {
          distance = xspace;
        }
      }
      else {
        if(hasLocation(myX0, object.getY0()) || hasLocation(myX0, object.getYn())) {
          distance = xspace;
        }
      }
    }
  }

  return distance;
}