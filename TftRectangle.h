#ifndef TFT_RECTANGLE_H
#define TFT_RECTANGLE_H

#include <Adafruit_GFX.h>    // Required for Adafruit_ST7789
#include <Adafruit_ST7789.h> // For tft object

//Directions -- Defined such that multiplying direction with -1 flips direction and secondary (e.g.,) UPLEFT = UP + LEFT
#define NONE 1
#define UP -2
#define DOWN 2
#define LEFT -5
#define RIGHT 5
#define CLOCKWISE 10
#define COUNTERCLOCKWISE -10

class TftRectangle {
  public:
    void init(Adafruit_ST7789 &newTft, int16_t newX0, int16_t newY0, int16_t newWidth, int16_t newHeight, uint16_t color);
    int16_t getX0();
    int16_t getY0();
    int16_t getXn();
    int16_t getYn();
    int16_t getMidx();
    int16_t getMidy();
    int16_t getWidth();
    int16_t getHeight();
    uint16_t getColor();
    void translate(uint16_t originalBgColor, int16_t newX0, int16_t newY0);
    bool hasLocation(int16_t xloc, int16_t yloc);
    bool withinBounds(int16_t bounds[4], bool &upbound, bool &downBound, bool &leftBound, bool &rightBound);
    void changeColor(uint16_t newColor);

    //Labels override both faces and outlines
    void addLabel(String text, int16_t textSize, uint16_t textColor);
    void changeLabelText(String newText);
    void changeLabelColor(uint16_t newTextColor);
    void removeLabel();

    //Outlines get overridden by face and labels
    void addOutline(int16_t padding, int16_t thickness, uint16_t color);
    void changeOutlineColor(uint16_t newColor);
    void removeOutline();
    
    //Faces overrides outlines and gets overridden by labels. The face is forced to be within bounds of the rectangle
    void addFace(int16_t direction, int16_t padding, int16_t thickness, uint16_t faceColor);
    int16_t getFaceDirection();
    void changeFaceDirection(int16_t newFaceDirection);
    //Direction is either CLOCKWISE or COUNTERCLOCKWISE, no movement otherwise
    void rotateFace(int16_t number, int16_t direction); 
    void changeFaceColor(uint16_t newColor);
    void removeFaceColor();

    //This does not restore design
    void clipAllSides(int16_t nOfPixels, uint16_t outsideColor);

  protected:
    void restoreDesign();
    int16_t myX0, myY0, myWidth, myHeight, myXn, myYn;
    bool hasLabel = false;
    bool hasFace = false;
    bool hasOutline = false;
    String myLabel = "";
    int16_t myLabelSize;
    int16_t myFaceDirection, myFacePadding, myFaceThickness;
    int16_t myOutlinePadding, myOutlineThickness;
    uint16_t myColor, myOutlineColor, myFaceColor, myLabelColor;
    Adafruit_ST7789 *tft;
};

#endif