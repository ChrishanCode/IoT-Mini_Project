#include <Arduino.h>
#include <SPIFFS.h>
#include <FS.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <EEPROM.h>
#include <time.h>
#include <LiquidCrystal_I2C.h>
#include <freertos/FreeRTOS.h>
#include <FreeRTOSConfig.h>
#include <Arduino_JSON.h>
#include "esp_task_wdt.h"
#include <Update.h>

/* ****************** device pin map v2 **********************************
Digital Pins------->> [D1,D2,D3,D4,D5,D6,D7,D8,D9,D10] = [13,16,17,18,19,23,25,26,27,32] - D1,D2 can make OUTPUT
Analog Pins-------->> [A1,A2,A3] = [33,34,35]
Relay Output Pin--->> [No1,NO2]  = [4,14]
I2C Pin------------>> [SCL,SDA]  = [22,21]
UART Pin----------->> [Rx,Tx]    = [16,17]
Buzzer Pin--------->> 12
LED Pin------------>> 5
Button PIn--------->> 15

*/

#define LED_PIN 5        // Pin to which the WS2812B LED is connected
#define NUM_LEDS 1       // Number of LEDs
#define LED_TYPE WS2812B // LED type

// aditional Display LEDs
#define GREEN_LED 14
#define RED_LED 4
#define COUNT_READY_LED 13 // D1 PIn

// System Pin
#define shooterPin 32  // D10
#define shooterPin2 27 // D9
#define buzzrPin 12
#define helpInterruptPin 15
#define userConfigPin 2

#define post_data_size 600

/* ****************** END **********************************/

extern const char *rootCACertificate;

extern TaskHandle_t wifiTaskHandle;
// extern TaskHandle_t wifiTaskHandle;
// extern TaskHandle_t shooterTaskHandle;
// extern TaskHandle_t lcdTaskHandle;
// extern TaskHandle_t shifAlgoTaskHandle;
// extern TaskHandle_t localHostTaskHandel;

extern uint16_t activePostTime;
extern const uint16_t setActivePostTime;
extern byte heartbeatPostTime;
extern byte setHeartbeatPostTime;

// extern WiFiClient client;
extern HTTPClient http;
extern AsyncWebServer server;
extern LiquidCrystal_I2C display;

extern bool Sflag;
extern bool shooterFlag;
extern bool shooterFlag2;
extern bool proR;
extern bool rgbActive;
extern bool postFlag;

extern byte resetBit;
extern byte newBit;
extern byte lastbit;
extern byte eepromOpenTime;
extern byte taskActive;
extern byte restTryConut;
extern byte otaBit;
extern byte version;
extern byte postFlagCount;

extern const int ADDRESS1;
extern const int ADDRESS2;
extern const int ADDRESS3;
extern const int ADDRESS4;
extern const int ADDRESS10;
extern const int ADDRESS11;
extern const int ADDRESS12;
extern const int ADDRESS13;
extern const int ADDRESS14;
extern const int ADDRESS15;
extern const int ADDRESS16;
extern const int ADDRESS17;
extern const int ADDRESS18;
extern const int ADDRESS19;
extern const int ADDRESS20;
extern const int ADDRESS21;
extern const int ADDRESS22;
extern const int ADDRESS23;
extern const int ADDRESS24;
extern const int ADDRESS25;
extern const int ADDRESS26;
extern const int ADDRESS27;
extern const int ADDRESS28;

extern const char *dataStrToChar;
extern const int apiMax;
extern const int FactoryCodeMax;
extern const int PlantCodeapiMax;
extern const int ModuleCodeMax;

extern int minElapsed;
extern int minElapsed1;
extern int shooterDelay1;
extern int shooterDelay2;
extern int previousShooterDelay1;
extern int previousShooterDelay2;
extern int offTime;
extern int time1;
extern int t;
extern int t1;
extern int tryis;

extern const char *ssid;
extern const char *password;

extern IPAddress local_IP;
extern IPAddress gateway;
extern IPAddress subnet;
extern IPAddress primaryDNS;
extern IPAddress secondaryDNS;
extern IPAddress local_ip;

extern char post_data[];
extern char post_data1[];
extern char readValueChar1[];
extern char readValueChar2[];
extern char readValueChar3[];
extern char readValueChar4[];
extern char macAddress[];

extern const char *serverName;
extern const char *serverName1;
extern const char *update_url;

extern const char *ntpServer;
extern const int ntpPort;

extern unsigned long elapsedTime1, previousTime5;
extern unsigned long elapsedTime2, previousTime10;
extern unsigned long serverUnix;
extern unsigned long shooterCount, previousShooterCount, previousShooterCount2;
extern unsigned long shooterCount2;
extern unsigned long interruptTime;
extern unsigned long interruptTime2;

extern String payload;
extern String mac;
extern String macStrNoColons;
extern String apiToken;
extern String FactoryCode;
extern String PlantCode;
extern String ModuleCode;

extern String defaultUserName;
extern String defaultPassword;
extern String operatorPassKey;
extern String activeUserName;
extern String activePassword;
extern String localHostCheckout;

extern String inputdata1;
extern String inputdata2;
extern String inputdata3;
extern String inputdata4;
extern String inputdata5;

extern uint32_t oneSecCount4;

extern unsigned long epshooterCount;
extern unsigned long epshooterCount2;
extern byte eplastbit;
extern byte epnewBit;
extern byte eptaskActive;
extern bool eploginBit;
extern byte epversion;

extern unsigned long ephourCount1;
extern unsigned long ephourCount2;
extern unsigned long ephourCount3;
extern unsigned long ephourCount4;
extern unsigned long ephourCount5;
extern unsigned long ephourCount6;
extern unsigned long ephourCount7;
extern unsigned long ephourCount8;

extern int epshooterDelay1;
extern int epshooterDelay2;
extern int epsetHourTarget;

extern bool shift1;
extern bool shift2;
extern bool ledActive;
extern bool lastLedStatus;
extern bool currentLedStatus;
extern bool lcdReset;

extern int currentHour1;
extern int currentHour2;
extern int setHourTarget;
extern int previousSetHourTarget;
extern int targetCheckMinit;
extern int currentHour;
extern int preHour;
extern int currentMinits;

extern float startTime1;
extern float startTime2;
extern float finishGarment;

extern unsigned long hourCount1;
extern unsigned long hourCount2;
extern unsigned long hourCount3;
extern unsigned long hourCount4;
extern unsigned long hourCount5;
extern unsigned long hourCount6;
extern unsigned long hourCount7;
extern unsigned long hourCount8;

extern uint32_t ledActiveCount;
extern time_t timestamp;

extern byte LT[8];
extern byte UB[8];
extern byte RT[8];
extern byte LL[8];
extern byte LB[8];
extern byte LR[8];
extern byte MB[8];
extern byte block[8];

extern hw_timer_t *OneSec_Timer;
