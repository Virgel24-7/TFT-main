#include "TftRectangle.h"
#include <SPI.h>

void TftRectangle::init(Adafruit_ST7789 &newTft, int16_t newX0, int16_t newY0, int16_t newWidth, int16_t newHeight, uint16_t color) {
  myX0 = newX0;
  myY0 = newY0;
  myWidth = newWidth;
  myHeight = newHeight;
  myColor = color;
  myXn = myX0 + myWidth - 1;
  myYn = myY0 + myHeight - 1;
  
  tft = &newTft;
  tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
}

int16_t TftRectangle::getX0() {
  return myX0;
}

int16_t TftRectangle::getY0() {
  return myY0;
}

int16_t TftRectangle::getXn() {
  return myXn;
}

int16_t TftRectangle::getYn() {
  return myYn;
}

int16_t TftRectangle:: getMidx() {
  int16_t xm = ((myXn + myX0) / 2);
  return xm;
}

int16_t TftRectangle:: getMidy() {
  int16_t ym = ((myYn + myY0) / 2);
  return ym;
}

int16_t TftRectangle:: getWidth() {
  return myWidth;
}

int16_t TftRectangle:: getHeight() {
  return myHeight;
}

void TftRectangle::translate(uint16_t originalBgColor, int16_t newX0, int16_t newY0) {
  tft->fillRect(myX0, myY0, myWidth, myHeight, originalBgColor);
  myX0 = newX0;
  myY0 = newY0;
  myXn = myX0 + myWidth - 1;
  myYn = myY0 + myHeight - 1;
  
  restoreDesign();
}

bool TftRectangle::hasLocation(int16_t xloc, int16_t yloc) {
  return (xloc >= myX0 && xloc <= myXn && yloc >= myY0 && yloc <= myYn);
}

bool TftRectangle::withinBounds(int16_t bounds[4], bool &withinupbound, bool &withindownbound, bool &withinleftbound, bool &withinrightbound) {
  withinupbound = myY0 >= bounds[0];
  withindownbound = myYn <= bounds[1];
  withinleftbound = myX0 >= bounds[2];
  withinrightbound = myXn <= bounds[3];

  return (withinupbound && withindownbound && withinleftbound && withinrightbound);
}

void TftRectangle::changeColor(uint16_t newColor) {
  myColor = newColor;
  restoreDesign();
}

void TftRectangle::addLabel(String text, int16_t textSize, uint16_t textColor) {
  hasLabel = true;
  myLabel = text;
  myLabelSize = textSize;
  myLabelColor = textColor;

  tft->setTextSize(textSize);
  tft->setTextColor(textColor);

  int16_t textX, textY;
  uint16_t textW, textH;
  tft->getTextBounds(text, 0, 0, &textX, &textY, &textW, &textH);

  int16_t cursorX = myX0 + (myWidth - textW) / 2;
  int16_t cursorY = myY0 + (myHeight - textH) / 2;
  tft->setCursor(cursorX, cursorY);
  tft->print(text);
}

void TftRectangle::changeLabelText(String newText) {
  if(!hasLabel) return;
  myLabel = newText;
  restoreDesign();
}

void TftRectangle::changeLabelColor(uint16_t newTextColor) {
  if(!hasLabel) return;
  myLabelColor = newTextColor;
  restoreDesign();
}

void TftRectangle::removeLabel() {
  if(!hasLabel) return;
  hasLabel = false;
  restoreDesign();
}

void TftRectangle::addOutline(int16_t padding, int16_t thickness, uint16_t color) {
  hasOutline = true;
  myOutlinePadding = padding;
  myOutlineThickness = thickness;
  myOutlineColor = color;
  for(int16_t i = 0; i < myOutlineThickness; i++) {
    tft->drawRect(myX0 + myOutlinePadding + i, myY0 + myOutlinePadding + i, myWidth - (myOutlinePadding * 2) - 2*i, myHeight - (myOutlinePadding * 2) - 2*i, myOutlineColor);
  }

  if(hasFace) addFace(myFaceDirection, myFacePadding, myFaceThickness, myFaceColor);
  else if(hasLabel) addLabel(myLabel, myLabelSize, myLabelColor);
}

void TftRectangle::changeOutlineColor(uint16_t newColor) {
  if(!hasOutline) return;
  myOutlineColor = newColor;
  restoreDesign();
}

void TftRectangle::removeOutline() {
  if(!hasOutline) return;
  hasOutline = false;
  restoreDesign();
}

void TftRectangle::addFace(int16_t direction, int16_t padding, int16_t thickness, uint16_t faceColor) {
  hasFace = true;
  myFacePadding = padding;
  myFaceThickness = thickness;
  myFaceColor = faceColor;
  myFaceDirection = direction;
  
  int16_t tempPadding = 0;
  int16_t tempThickness = 0;
  int16_t tempLength = 0;

  switch (direction) {
    case UP: {
      tempPadding = constrain(padding, 0, (myWidth - 1) / 2);
      tempThickness = constrain(thickness, 0, myHeight - tempPadding);
      tempLength = myWidth - 2*tempPadding;

      tft->fillRect(myX0 + tempPadding, myY0 + tempPadding, tempLength, tempThickness, faceColor);
      break;
    }
    case DOWN: {
      tempPadding = constrain(padding, 0, (myWidth - 1) / 2);
      tempThickness = constrain(thickness, 0, myHeight - tempPadding);
      tempLength = myWidth - 2*tempPadding;

      tft->fillRect(myX0 + tempPadding, (myYn + 1) - (tempPadding + tempThickness), tempLength, tempThickness, faceColor);
      break;
    }
    case LEFT: {
      tempPadding = constrain(padding, 0, (myHeight - 1) / 2);
      tempThickness = constrain(thickness, 0, myWidth - tempPadding);
      tempLength = myHeight - 2*tempPadding;

      tft->fillRect(myX0 + tempPadding, myY0 + tempPadding, tempThickness, tempLength, faceColor);
      break;
    }
    case RIGHT: {
      tempPadding = constrain(padding, 0, (myHeight - 1) / 2);
      tempThickness = constrain(thickness, 0, myWidth - tempPadding);
      tempLength = myHeight - 2*tempPadding;

      tft->fillRect((myXn + 1) - (tempPadding + tempThickness), myY0 + tempPadding, tempThickness, tempLength, faceColor);
      break;
    }
  }

  if(hasLabel) addLabel(myLabel, myLabelSize, myLabelColor);
}

int16_t TftRectangle::getFaceDirection() {
  if(!hasFace) return NONE;
  return myFaceDirection;
}

void TftRectangle::changeFaceDirection(int16_t newFaceDirection) {
  if(!hasFace) return;
  myFaceDirection = newFaceDirection;
  restoreDesign();
}

void TftRectangle::rotateFace(int16_t number, int16_t direction) {
  if(!hasFace) return;
  int16_t tempDirection = myFaceDirection;

  for(int16_t i = 0; i < number; i++) {
    switch(tempDirection) {
      case UP: tempDirection = direction == CLOCKWISE? RIGHT: COUNTERCLOCKWISE? LEFT: UP; break;
      case DOWN: tempDirection = direction == CLOCKWISE? LEFT: COUNTERCLOCKWISE? RIGHT: DOWN; break;
      case LEFT: tempDirection = direction == CLOCKWISE? UP: COUNTERCLOCKWISE? DOWN: LEFT; break;
      case RIGHT: tempDirection = direction == CLOCKWISE? DOWN: COUNTERCLOCKWISE? UP: RIGHT; break;
    }
  }
  
  myFaceDirection = tempDirection;
  restoreDesign();
}

void TftRectangle::changeFaceColor(uint16_t newColor) {
  if(!hasFace) return;
  myFaceColor = newColor;
  restoreDesign();
}

void TftRectangle::removeFaceColor() {
  if(!hasFace) return;
  hasFace = false;
  restoreDesign();
}

void TftRectangle::clipAllSides(int16_t nOfPixels, uint16_t outsideColor) {
  addOutline(0, nOfPixels, outsideColor);
  myX0 += nOfPixels;
  myXn -= nOfPixels;
  myY0 += nOfPixels;
  myYn -= nOfPixels;

  myWidth = myXn - myX0 + 1;
  myHeight = myYn - myY0 + 1;
}

void TftRectangle::restoreDesign() {
  tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
  if(hasOutline) addOutline(myOutlinePadding, myOutlineThickness, myOutlineColor);
  else if(hasFace) addFace(myFaceDirection, myFacePadding, myFaceThickness, myFaceColor);
  else if(hasLabel) addLabel(myLabel, myLabelSize, myLabelColor);
}
