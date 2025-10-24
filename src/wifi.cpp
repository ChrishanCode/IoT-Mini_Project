#include <Arduino.h>
#include <variable.h>

void wifisetup();
void wifiUpdate();
void wifiHandle(void *parameter)
{
    while (1)
    {
        wifiUpdate();
        vTaskDelay(1200 / portTICK_PERIOD_MS);
    }
}

void wifiUpdate()
{
}

void wifisetup()
{
    // WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS);
    WiFi.begin(ssid, password);
    Serial.println("Connecting");
    while (WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
    Serial.println("");
    Serial.print("Connected to WiFi network with IP Address: ");
    Serial.println(WiFi.localIP());
}