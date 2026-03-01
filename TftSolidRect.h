#ifndef TFT_SOLID_RECT_H
#define TFT_SOLID_RECT_H

#include "TftRectangle.h"

class TftSolidRect : public TftRectangle {
  public:
    const int16_t* getBounds() const;
    void setBounds(int16_t newBounds[]);
    int16_t move(int16_t myDirection, int16_t pixelSpeed, uint16_t bgColor);
    int16_t pushObjects(TftSolidRect* objectArr[], int16_t numOfObjects, int16_t direction, int16_t speed, uint16_t bgColor);
    bool moveCircular(int16_t myDirection, int16_t pixelSpeed, uint16_t bgColor);
    bool amICollisionObject();
    void setCollision(bool state);
    bool amIMovable();
    void setMovable(bool state);
    int16_t willCollideObjectAt(TftSolidRect &object, int16_t pixelSpeed, int16_t direction);

  protected:
    bool isCollisionObject = false;
    bool isMovable = false;
    int16_t myBounds[4];
};

#endif