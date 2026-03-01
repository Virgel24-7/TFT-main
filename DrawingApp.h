#ifndef DRAWING_APP_H
#define DRAWING_APP_H

#include <Adafruit_ST7789.h>
#include <ESP8266WiFi.h>
#include <time.h>
#include <WiFiClientSecure.h>
#include <Arduino.h>
#include <XPT2046_Touchscreen.h>

extern Adafruit_ST7789 tft;
extern XPT2046_Touchscreen ts;
extern SPISettings tsSPISettings;

#include <SPI.h>
#include "TftRectangle.h"
#include "TftCanvas.h"
#include "Colors.h"

#define ENABLE_USER_AUTH
#define ENABLE_DATABASE
#include <FirebaseClient.h>

#define WIFI_SSID "espwifi"
#define WIFI_PASSWORD "12345678"
#define API_KEY "AIzaSyDpwjtz4nnkFDeNbAxDGY0tfkjQprQLlF4"
#define DATABASE_URL "https://lcd-drawing-app-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define USER_EMAIL "esp8266@gmail.com"
#define USER_PASSWORD "esp8266"

extern WiFiClientSecure ssl_client;
extern AsyncClientClass aClient;
extern UserAuth user_auth;
extern FirebaseApp app;
extern RealtimeDatabase Database;

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

// --- Colors and Canvas (16-bit) ---
#define COLORPERPAGE 7  //Better if this + 1 is a factor of tft.witdth()
#define CANVASBACKGROUND 0x0000 //Background of canvas
#define CANVAS_WIDTH 240    //Should be less than or equal to 240
#define CANVAS_HEIGHT 200     //Should be less than or equal to 200
#define NETCANVAS_WIDTH 110    //With Internet -- Should be less than or equal to 240
#define NETCANVAS_HEIGHT 90     //With Internet -- Should be less than or equal to 200
#define CHUNK_MULTIPLIER 5

// --- Screen Dimensions ---
#define TFT_WIDTH  240
#define TFT_HEIGHT 320

class DrawingApp {
  protected:
    //Internal Functions
    void createSizes(int x, int y, int w, int h);
    void createColors(int x, int y, int w, int h);
    bool isTouched(int16_t& x, int16_t& y);
    void waitConnection();
    static void processData(AsyncResult &aResult);
    void sendToFirebase(char* const bigString);
    String base64EncodeChunk(const uint8_t* data, size_t len);

    //Internal States and Variables
    // --- Constants (change to accomodate more sizes) ---
    static const int numsizes = 6;
    const int sizes[numsizes] = {2, 6, 12, 18, 24, 50}; //Use even values for more accurate result.
    bool isInternet = false;
    int currcolpage = 1;
    int numpages = (NUM_COLORS + COLORPERPAGE - 1) / COLORPERPAGE;
    uint16_t currColors[COLORPERPAGE];
    int prevcolidx = 1;
    int currcolidx = 1;
    int prevsizeidx = 0;
    int sizeidx = 0;
    long savetime = 0;
    const long msbeforecancel = 120000;   //2 minutes

    //Custom objects
    TftRectangle clearbtn;
    TftRectangle fillbtn;
    TftRectangle savebtn;
    TftRectangle sizefield;
    TftRectangle sizebtns[numsizes];
    TftRectangle colorflip;
    TftRectangle colorfield;
    TftRectangle colorbtns[NUM_COLORS];
    TftCanvas canvas;

    bool isBuffer = false;

    // Static member variables for Firebase callbacks
    static bool pushDone;
    static bool chunkPushed;
    static String sessionid;
  public:
    void startApp();
};

#endif
