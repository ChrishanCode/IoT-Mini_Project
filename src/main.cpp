#include <Arduino.h>
#include <variable.h>
#include <LCD.h>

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

void wifisetup();
void wifiUpdate();
void shooter();
void printGoodCount(unsigned long goodCount);
void printBigDigit(uint8_t digit, uint8_t column);
void printRejectCount(unsigned long rejectCount);
void printTime(int hour, int mint);
void printSetValues(int value, int row, int colom);
void wifiHandle(void *parameter);
void clearRowColumn(int row, int col);
void shooterHandle(void *parameter);

void IRAM_ATTR onTimer()
{
  oneSecCount4++;
}

void setup()
{
  WiFi.mode(WIFI_STA);
  Serial.begin(115200);
  // SPI.begin();
  EEPROM.begin(512);

  configTime(0, 0, ntpServer);
  OneSec_Timer = timerBegin(0, 80, true);
  timerAttachInterrupt(OneSec_Timer, &onTimer, true);
  timerAlarmWrite(OneSec_Timer, 1000000, true);
  timerAlarmEnable(OneSec_Timer);

  pinMode(buzzrPin, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(COUNT_READY_LED, OUTPUT);
  pinMode(shooterPin, INPUT);
  pinMode(shooterPin2, INPUT);
  pinMode(userConfigPin, INPUT);
  pinMode(helpInterruptPin, INPUT);

  digitalWrite(COUNT_READY_LED, HIGH);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, HIGH);
  // digitalWrite(buzzrPin, HIGH);

  // for (int i = 0; i < 512; i++)
  // {
  //   EEPROM.write(i, 0);
  //   Serial.println("eeprom cleaning");
  // }
  // EEPROM.commit();

  Serial.println("SAT Mode");
  wifisetup();
  display.init();
  display.backlight();
  display.clear();
  display.setCursor(0, 0);
  display.print("Connected IP,");
  display.setCursor(0, 1);
  display.print(WiFi.localIP());
  display.setCursor(-4, 2);
  display.print("Device MAC,");
  display.setCursor(-4, 3);
  display.print(macStrNoColons);
  display.setCursor(4, 2);
  display.print("PCH");
  printSetValues(0, 4, 3);
  display.setCursor(8, 2);
  display.print("Time");
  printTime(00, 00);

  display.createChar(0, LT);
  display.createChar(1, UB);
  display.createChar(2, RT);
  display.createChar(3, LL);
  display.createChar(4, LB);
  display.createChar(5, LR);
  display.createChar(6, MB);
  display.createChar(7, block);

  xTaskCreate(wifiHandle, "wifiPost", 1024 * 20, NULL, 1, NULL);
  xTaskCreate(lcdUpdate, "lcd", 1024 * 10, NULL, 4, NULL);
  xTaskCreate(shooterHandle, "shooters", 1024 * 10, NULL, 3, NULL);

  attachInterrupt(digitalPinToInterrupt(shooterPin), shooter, CHANGE);
}

void loop()
{
}

void shooterHandle(void *parameter)
{
  while (1)
  {
    Serial.print("shooterCount1:");
    Serial.println(shooterCount);
    Serial.print("pin1:");
    Serial.println(digitalRead(shooterPin));

    if (shooterCount != previousShooterCount)
    {
      digitalWrite(buzzrPin, HIGH);
      vTaskDelay(50 / portTICK_PERIOD_MS);
      digitalWrite(buzzrPin, LOW);
      previousShooterCount = shooterCount;
    }
  }
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}

void shooter()
{
  // Serial.println("shoter pin 1 trig");
  detachInterrupt(digitalPinToInterrupt(shooterPin));
  if (digitalRead(shooterPin) == HIGH && Sflag == 0)
  {
    Sflag = 1;
  }

  if (Sflag = 1 && digitalRead(shooterPin) == LOW)
  {
    interruptTime2 = millis();
    elapsedTime2 = interruptTime2 - previousTime10;
    if (elapsedTime2 >= minElapsed1)
    { // ALL cases left >= min time
      previousTime10 = interruptTime2;
      shooterCount++;
      Sflag = 0;
      digitalWrite(COUNT_READY_LED, LOW);
    }
  }
  attachInterrupt(digitalPinToInterrupt(shooterPin), shooter, CHANGE);
}
