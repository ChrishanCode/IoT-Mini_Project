#include <Arduino.h>
#include "variable.h"

const char *rootCACertificate = R"EOF(
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)EOF";

TaskHandle_t wifiTaskHandle = NULL;
// TaskHandle_t shooterTaskHandle = NULL;
// TaskHandle_t lcdTaskHandle = NULL;
// TaskHandle_t shifAlgoTaskHandle = NULL;
// TaskHandle_t localHostTaskHandel = NULL;

AsyncWebServer server(80);
LiquidCrystal_I2C display(0x27, 16, 4);

bool Sflag = 0;
bool shooterFlag = 0;
bool shooterFlag2 = 0;
bool proR = 0;
bool rgbActive = 1;
bool postFlag = 0;

byte heartbeatPostTime = 0;
byte setHeartbeatPostTime = 20;

uint16_t activePostTime = 0;
const uint16_t setActivePostTime = 10; // data posting time in seconds

byte resetBit = 0;
byte newBit = 0;
byte lastbit = 0;
byte eepromOpenTime = 60;
byte taskActive = 0;
byte restTryConut = 0;
byte otaBit = 0;
byte version = 1;
byte postFlagCount = 0;

const int ADDRESS1 = 0;
const int ADDRESS2 = 4;
const int ADDRESS3 = 10;
const int ADDRESS4 = 20;
const int ADDRESS10 = 100;
const int ADDRESS11 = 501;
const int ADDRESS12 = 150;

// address for hour base shooter count
const int ADDRESS13 = 200;
const int ADDRESS14 = 204;
const int ADDRESS15 = 208;
const int ADDRESS16 = 212;
const int ADDRESS17 = 216;
const int ADDRESS18 = 220;
const int ADDRESS19 = 224;
const int ADDRESS20 = 228;
const int ADDRESS21 = 232;
const int ADDRESS22 = 236;
const int ADDRESS23 = 240;
const int ADDRESS24 = 244;

const int ADDRESS25 = 250; // API Token
const int ADDRESS26 = 300; // Factory Code
const int ADDRESS27 = 350; // Plant Code
const int ADDRESS28 = 420; // Module Code

const char *dataStrToChar;
const int apiMax = 24;          // Define a maximum length for safety
const int FactoryCodeMax = 10;  // Define a maximum length for safety
const int PlantCodeapiMax = 10; // Define a maximum length for safety
const int ModuleCodeMax = 10;   // Define a maximum length for safety

int minElapsed = 3000;  // shooter 01 trig delay time ms
int minElapsed1 = 3000; // shooter 02 trig delay time ms
int shooterDelay1 = 0;
int shooterDelay2 = 0;
int previousShooterDelay1 = 0;
int previousShooterDelay2 = 0;
int offTime; // shooter off time s
int time1 = 0;
int t = 200;
int t1 = 50;
int tryis = 0;

const char *ssid = "IoT";
const char *password = "";
//  const char *ssid = "Dialog 4G 667";
//  const char *password = "72dbDFD3";
// const char *ssid = "SLTMobitel 4G";
// const char *password = "6CCA54B5";
// const char *ssid = "UTECH2.4G";
// const char *password = "Utech@54321";
// const char *ssid = "HUAWEI_E5576_CD9B_Guest";
// const char *password = "11005326";
// const char *ssid = "Dialog 4G 714";
// const char *password = "";
// const char* ssid = "Dialog 4G 467";
// const char* password = "52F7c0c3";
// const char *ssid = "Stanley ";
// const char *password = "Shan1Ka96";
// const char *ssid = "SLT_FIBRE";
// const char *password = "Xtc$20242024";
// const char *ssid = "Pixel";
// const char *password = "chrishan@123";

// Static IP configuration
IPAddress local_IP(192, 168, 1, 100);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);

IPAddress local_ip(192, 168, 1, 10); // local host IP

// test API-> dKUX8mmZUbOc1uIeSNhi , 12yldg6jILHbjQRsSLgU , ET9Xs2e3hp2tD6LuuZTk , n8AIOag5CzTy3hmn5bZu , zPiIlzI092FyrtpTKn6I , xdKwTU0LMMbzAxwm5pPK

char post_data[post_data_size] = {0};           // Initialize buffer with zeros
char post_data1[100] = {0};                     // Initialize buffer with zeros
char readValueChar1[apiMax + 1] = {0};          // Initialize buffer with zeros
char readValueChar2[PlantCodeapiMax + 1] = {0}; // Initialize buffer with zeros
char readValueChar3[FactoryCodeMax + 1] = {0};  // Initialize buffer with zeros
char readValueChar4[ModuleCodeMax + 1] = {0};   // Initialize buffer with zeros
char macAddress[13] = {0};                      // Initialize buffer with zeros

const char *serverName = "https://staging.mas.utech-iiot.lk/devices/assetDataJson_mas";        //"http://utech-iiot.lk/enmonqa/public/api/assetDataJson_mas"; //"http://utech.com.lk/utemms/public/api/assetDataJson";
const char *serverName1 = "https://staging.mas.utech-iiot.lk/devices/heartBeat";               //"http://utech.com.lk/utemms/public/api/heartBeat"; "https://staging.mas.utech-iiot.lk/devices/heartBeat"
const char *update_url = "https://raw.githubusercontent.com/ChrishanCode/testOTA/main/tt.bin"; // OTA test update URL

// const char *update_url = "https://staging.mas.utech-iiot.lk/devices/download?api_token=H8GoazCg4zcBTk06mexk"; //"https://utech.com.lk/utemms/public/api/download?api_token=n5pkXgRQmrqN7u3oiPzv";
// NTP and network configurations
const char *ntpServer = "pool.ntp.org";
const int ntpPort = 123;

unsigned long elapsedTime1, previousTime5;
unsigned long elapsedTime2, previousTime10;
unsigned long serverUnix = 0;
unsigned long shooterCount = 0, previousShooterCount = 0, previousShooterCount2 = 0;
unsigned long shooterCount2 = 0;
unsigned long interruptTime = 0;
unsigned long interruptTime2 = 0;

String payload;
String mac = "";
String macStrNoColons = "";
String apiToken = "";
String FactoryCode = "";
String PlantCode = "";
String ModuleCode = "";

// local hositng APP data
String defaultUserName = "Admin";
String defaultPassword = "admin@2025";
String operatorPassKey = "000";
String activeUserName = "";
String activePassword = "";
String localHostCheckout = "";

String inputdata1 = "";
String inputdata2 = "";
String inputdata3 = "";
String inputdata4 = "";
String inputdata5 = "";

uint32_t oneSecCount4 = 0;

// eeprom data variables
unsigned long epshooterCount = 0;
unsigned long epshooterCount2 = 0;
byte eplastbit = 0;
byte epnewBit = 0;
byte eptaskActive = 0;
bool eploginBit;
byte epversion = 0;

unsigned long ephourCount1 = 0;
unsigned long ephourCount2 = 0;
unsigned long ephourCount3 = 0;
unsigned long ephourCount4 = 0;
unsigned long ephourCount5 = 0;
unsigned long ephourCount6 = 0;
unsigned long ephourCount7 = 0;
unsigned long ephourCount8 = 0;

int epshooterDelay1 = 0;
int epshooterDelay2 = 0;
int epsetHourTarget = 0;

//////////////////////////////////////////////////////// for new added LCD and Calculation variables

bool shift1 = 1;
bool shift2 = 0;
bool ledActive = 0;
bool lastLedStatus = 1;
bool currentLedStatus = 1;
bool lcdReset = 0;

int currentHour1 = 0;
int currentHour2 = 0;
int setHourTarget = 0;
int previousSetHourTarget = 0;
int targetCheckMinit = 55;
int currentHour = 0;
int preHour = 0;
int currentMinits = 0;

float startTime1 = 6.00;
float startTime2 = 14.00;
float finishGarment = 0.0;

unsigned long hourCount1 = 0;
unsigned long hourCount2 = 0;
unsigned long hourCount3 = 0;
unsigned long hourCount4 = 0;
unsigned long hourCount5 = 0;
unsigned long hourCount6 = 0;
unsigned long hourCount7 = 0;
unsigned long hourCount8 = 0;

uint32_t ledActiveCount = 0;
time_t timestamp = serverUnix;

byte LT[8] =
    {
        B00111,
        B01111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111};

byte UB[8] =
    {
        B11111,
        B11111,
        B11111,
        B00000,
        B00000,
        B00000,
        B00000,
        B00000};

byte RT[8] =
    {
        B11100,
        B11110,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111};

byte LL[8] =
    {
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B01111,
        B00111};

byte LB[8] =
    {
        B00000,
        B00000,
        B00000,
        B00000,
        B00000,
        B11111,
        B11111,
        B11111};

byte LR[8] =
    {
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11110,
        B11100};

byte MB[8] =
    {
        B11111,
        B11111,
        B11111,
        B00000,
        B00000,
        B00000,
        B11111,
        B11111};

byte block[8] =
    {
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111,
        B11111};

hw_timer_t *OneSec_Timer = NULL;