#include "TftRectEntity.h"

void TftRectEntity::initMovement(int16_t speed, int16_t bufferwidth, int16_t bufferheight, int16_t bounds[4]) {
  mySpeed = speed;
  myBufferWidth = bufferwidth;
  myBufferHeight = bufferheight;
  setBounds(bounds);
}

//Returns distance moved in x and y using pointers
void TftRectEntity::moveToLocationSafely(int16_t xloc, int16_t yloc, uint16_t bgColor, int16_t& xdistance, int16_t& ydistance) {
  xdistance = 0;
  ydistance = 0;
  int16_t directionx, directiony;

  getDirection(xloc, yloc, myBufferWidth, myBufferHeight, directionx, directiony);
  xdistance = move(directionx, mySpeed, bgColor);
  ydistance = move(directiony, mySpeed, bgColor);
}

void TftRectEntity::moveAndPushObjects(TftSolidRect* objectArr[], int16_t numOfObjects, int16_t xloc, int16_t yloc, uint16_t bgColor, int16_t& xdistance, int16_t& ydistance) {
  xdistance = 0;
  ydistance = 0;
  int16_t directionx, directiony;
  getDirection(xloc, yloc, myBufferWidth, myBufferHeight, directionx, directiony);

  xdistance = pushObjects(objectArr, numOfObjects, directionx, mySpeed, bgColor);
  ydistance = pushObjects(objectArr, numOfObjects, directiony, mySpeed, bgColor);
}

bool TftRectEntity::overlapsObject(TftSolidRect& object) {
  return (hasLocation(object.getX0(), object.getY0()) ||
    hasLocation(object.getX0(), object.getYn()) ||
    hasLocation(object.getXn(), object.getY0()) ||
    hasLocation(object.getXn(), object.getYn())
  );
}

bool TftRectEntity::canSeeObject(TftSolidRect &object, int16_t visionDistance, int16_t visionBufferWidth, int16_t visionBufferHeight) {
  if(!hasFace) return false;

  bool canSee = false;

  if(myFaceDirection == UP || myFaceDirection == DOWN) {
    int16_t leftvisionbound = getX0() - ((getWidth()/2) * (visionBufferWidth - 1));
    int16_t rightvisionbound = getXn() + ((getWidth()/2) * (visionBufferWidth - 1));
    if(!(object.getXn() >= leftvisionbound && object.getX0() <= rightvisionbound))  return false;

    if(myFaceDirection == UP) canSee = (getY0() - object.getYn() <= visionDistance);
    else  canSee = (object.getY0() - getYn() <= visionDistance);
  }
  else if(myFaceDirection == LEFT || myFaceDirection == RIGHT) {
    int16_t upvisionbound = getY0() - ((getHeight()/2) * (visionBufferHeight - 1));
    int16_t downvisionbound = getYn() + ((getHeight()/2) * (visionBufferHeight - 1));
    if(!(object.getYn() >= upvisionbound && object.getY0() <= downvisionbound)) return false;

    if(myFaceDirection == LEFT) canSee = (getX0() - object.getXn() <= visionDistance);
    else canSee = (object.getX0() - getXn() <= visionDistance);
  }

  return canSee;
}

bool TftRectEntity::objectWithinRadius(TftSolidRect &object, int16_t pixelRadius) {
  //Use 8 points (corners and edge-centers) checked clockwise from top-left

  if(abs(object.getYn() - myY0) <= pixelRadius) {
    if(abs(object.getXn() - myX0) <= pixelRadius) return true;
    if(abs(object.getMidx() - getMidx()) <= pixelRadius) return true;
    if(abs(object.getX0() - myXn) <= pixelRadius) return true;
  }

  if(abs(object.getX0() - myXn) <= pixelRadius && abs(object.getMidy() - getMidy()) <= pixelRadius) return true;
  if(abs(object.getX0() - myXn) <= pixelRadius && abs(object.getY0() - myYn) <= pixelRadius) return true;
  if(abs(object.getMidx() - getMidx()) <= pixelRadius && abs(object.getY0() - myYn) <= pixelRadius) return true;
  if(abs(object.getXn() - myX0) <= pixelRadius && abs(object.getY0() - myYn) <= pixelRadius) return true;
  if(abs(object.getXn() - myX0) <= pixelRadius && abs(object.getMidy() - getMidy()) <= pixelRadius) return true; 

  return false;
}

void TftRectEntity::getDirection(int16_t xloc, int16_t yloc, int16_t bufferWidth, int16_t bufferHeight, int16_t &directionx, int16_t &directiony) {
  directionx = NONE;
  directiony = NONE;

  if(!hasLocation(xloc, yloc)) {
    /*
    tft->drawRect(0, upbound, 240, 1, ST77XX_BLACK);
    tft->drawRect(0, downbound, 240, 1, ST77XX_BLACK);
    tft->drawRect(leftbound, 0, 1, 320, ST77XX_BLACK);
    tft->drawRect(rightbound, 0, 1, 320, ST77XX_BLACK);
    */

    upbound = getY0() - ((getHeight()/2) * (bufferHeight - 1));
    downbound = getYn() + ((getHeight()/2) * (bufferHeight - 1));
    leftbound = getX0() - ((getWidth()/2) * (bufferWidth - 1));
    rightbound = getXn() + ((getWidth()/2) * (bufferWidth - 1));

    /*
    tft->drawRect(0, upbound, 240, 1, ST77XX_BLUE);
    tft->drawRect(0, downbound, 240, 1, ST77XX_BLUE);
    tft->drawRect(leftbound, 0, 1, 320, ST77XX_BLUE);
    tft->drawRect(rightbound, 0, 1, 320, ST77XX_BLUE);
    */

    directionx = NONE;
    directiony = NONE;

    if(yloc < upbound) {
      //Serial.println("UP");
      if(xloc < leftbound) {directionx = LEFT; directiony = UP;}
      else if(xloc >= leftbound && xloc < rightbound) directiony = UP;
      else {directionx = RIGHT; directiony = UP;}
    }
    else if(yloc >= upbound && yloc < downbound) {
      //Serial.println("MID");
      if(xloc < leftbound) directionx = LEFT;
      else if(xloc >= leftbound && xloc < rightbound) directionx = NONE;
      else directionx = RIGHT;
    }
    else {
      //Serial.println("DOWN");
      if(xloc < leftbound) {directionx = LEFT; directiony = DOWN;}
      else if(xloc >= leftbound && xloc < rightbound) directiony = DOWN;
      else {directionx = RIGHT; directiony = DOWN;}
    }

    Serial.println("Moving -- MyFaceDirection:" + String(myFaceDirection));
    Serial.println("DirectionX:" + String(directionx));
    Serial.println("DirectionY:" + String(directiony));
  }
}