#ifndef TFT_RECT_ENTITY_H
#define TFT_RECT_ENTITY_H

#include "TftSolidRect.h"

class TftRectEntity : public TftSolidRect {
  public:
    void initMovement(int16_t speed, int16_t bufferwidth, int16_t bufferheight, int16_t bounds[4]);
    //Returns distance moved in x and y using pointers
    void moveToLocationSafely(int16_t xloc, int16_t yloc, uint16_t bgColor, int16_t& xdistance, int16_t& ydistance);
    //Returns distance moved in x and y using pointers
    void moveAndPushObjects(TftSolidRect* objectArr[], int16_t numOfObjects, int16_t xloc, int16_t yloc, uint16_t bgColor, int16_t& xdistance, int16_t& ydistance);
    bool overlapsObject(TftSolidRect& object);
    //Make sure this has face
    bool canSeeObject(TftSolidRect &object, int16_t visionDistance, int16_t visionBufferWidth, int16_t visionBufferHeight);
    bool objectWithinRadius(TftSolidRect &object, int16_t pixelRadius);

  protected:
    void getDirection(int16_t xloc, int16_t yloc, int16_t bufferWidth, int16_t bufferHeight, int16_t &directionx, int16_t &directiony);
    int16_t upbound, downbound, leftbound, rightbound;
    int16_t mySpeed = 1;
    int16_t myBufferWidth = 1;
    int16_t myBufferHeight = 1;
};

#endif