
#include <WiFi.h>
#include <HTTPClient.h>
#include "esp_sleep.h"

// Wokwi WiFi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ThingSpeak Write API Key
const char* apiKey = "OTM9T9XAVYQPQJ2H";

// Sensor pin
#define SENSOR_PIN 34

// Sleep for 10 minutes
#define SLEEP_TIME 600

// Retain count across deep sleep
RTC_DATA_ATTR int bootCount = 0;

void setup() {

  Serial.begin(115200);
  delay(500);

  bootCount++;

  Serial.println("\n======================");
  Serial.println("ESP32 LOW POWER LOGGER");
  Serial.println("======================");

  Serial.print("Wake cycle: ");
  Serial.println(bootCount);

  // Read sensor
  int sensorValue = analogRead(SENSOR_PIN);

  Serial.print("Sensor Reading: ");
  Serial.println(sensorValue);

  // Connect WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    // Send data to ThingSpeak
    HTTPClient http;

    String url = "http://api.thingspeak.com/update?api_key=";
    url += apiKey;
    url += "&field1=";
    url += String(sensorValue);

    http.begin(url);

    int responseCode = http.GET();

    Serial.print("ThingSpeak Response: ");
    Serial.println(responseCode);

    if (responseCode == 200) {
      String response = http.getString();
      Serial.print("Entry ID: ");
      Serial.println(response);
    }

    http.end();

  } else {

    Serial.println("\nWiFi Connection Failed!");
  }

  // Turn off WiFi
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  Serial.println("WiFi OFF");

  // Configure timer wakeup
  Serial.println("Going to Deep Sleep...");
  Serial.println("Next wakeup in 10 minutes.");

  Serial.flush();

  esp_sleep_enable_timer_wakeup(
    (uint64_t)SLEEP_TIME * 1000000ULL
  );

  // Enter deep sleep
  esp_deep_sleep_start();
}

void loop() {
  // Not executed during normal deep sleep operation
}
