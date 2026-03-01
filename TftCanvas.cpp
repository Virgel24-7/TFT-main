#include "TftCanvas.h"
#include <SPI.h>

void TftCanvas::accessInternet() {
  accessnet = true;
}

bool TftCanvas::createBuffer() {
  if(myWidth == 0 || myHeight == 0) {
    return false;
  }
  size_t bufferSize = myWidth * myHeight;
  canvasBuffer = (char*)malloc(bufferSize + 1);
  if(!canvasBuffer) return false;

  tft->drawRect(myX0-2,myY0-2,myWidth+4,myHeight+4,ST77XX_WHITE);
  memset(canvasBuffer, (char)(33), bufferSize);
  canvasBuffer[bufferSize + 1] = '\0';
  return true;
}

void TftCanvas::clear() {
  tft->fillRect(myX0, myY0, myWidth, myHeight, myColor);
  if(accessnet) memset(canvasBuffer, (char)(33), myWidth * myHeight);
}

void TftCanvas::fillColor(uint16_t fillColor, int coloridx) {
  tft->fillRect(myX0, myY0, myWidth, myHeight, fillColor);
  if(accessnet) memset(canvasBuffer, (char)(coloridx + 33), myWidth * myHeight);
}

void TftCanvas::draw(int16_t xloc, int16_t yloc, int penSize, uint16_t penColor, int coloridx) {
  int startx = constrain(xloc - (penSize/2), myX0, myX0 + myWidth);
  int endx = constrain(xloc + (penSize/2), myX0, myX0 + myWidth);
  int starty = constrain(yloc - (penSize/2), myY0, myY0 + myHeight);
  int endy = constrain(yloc + (penSize/2), myY0, myY0 + myHeight);

  tft->fillRect(startx, starty, endx - startx, endy - starty, penColor);

  if(!accessnet) return;

  int penx0 = startx - myX0;
  int peny0 = starty - myY0;
  int penWidth = endx - startx;
  int penHeight = endy - starty;

  for (int i = peny0; i < peny0 + penHeight; i++) {
    for (int j = penx0; j < penx0 + penWidth; j++) {
      setPixel(j, i, coloridx);
    }
  }
}

void TftCanvas::setPixel(int xloc, int yloc, uint8_t coloridx) {
  if (!canvasBuffer) return;
  if (xloc < 0 || xloc >= myWidth || yloc < 0 || yloc >= myHeight) return;

  char ch = (char)(coloridx + 33);
  if (ch > 126) ch = 126;
  canvasBuffer[yloc * myWidth + xloc] = ch;
}

char* const TftCanvas::getCanvasBuffer() const {
  return canvasBuffer;
}

int16_t TftCanvas::getCanvasWidth() {
  return myWidth;
}

int16_t TftCanvas::getCanvasHeight() {
  return myHeight;
}