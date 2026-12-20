#include <Arduino.h>
#include <WiFi.h>
#include <string.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

// Copy secrets.example.h to secrets.h beside this file before uploading.
#include "secrets.h"

// ---------- ESP32 relay GPIO pins ----------
#define RELAY1 5    // Light 1
#define RELAY2 18   // Light 2
#define RELAY3 4    // Fan

// These relay modules are ACTIVE LOW:
// LOW  = relay ON
// HIGH = relay OFF

bool onLight1PowerState(const String &deviceId, bool &state) {
  digitalWrite(RELAY1, state ? LOW : HIGH);
  Serial.printf("Light 1: %s\n", state ? "ON" : "OFF");
  return true;
}

bool onLight2PowerState(const String &deviceId, bool &state) {
  digitalWrite(RELAY2, state ? LOW : HIGH);
  Serial.printf("Light 2: %s\n", state ? "ON" : "OFF");
  return true;
}

bool onFanPowerState(const String &deviceId, bool &state) {
  digitalWrite(RELAY3, state ? LOW : HIGH);
  Serial.printf("Fan: %s\n", state ? "ON" : "OFF");
  return true;
}

bool configurationOK = false;
bool cloudStarted = false;
bool wifiUp = false;
uint32_t lastAttempt = 0;

bool configured(const char *value, const char *placeholder) {
  return value[0] != '\0' && strcmp(value, placeholder) != 0;
}

bool validSettings() {
  return configured(WIFI_SSID, "YOUR_WIFI_SSID") &&
         configured(WIFI_PASSWORD, "YOUR_WIFI_PASSWORD") &&
         configured(APP_KEY, "YOUR_APP_KEY") &&
         configured(APP_SECRET, "YOUR_APP_SECRET") &&
         configured(LIGHT1_ID, "YOUR_LIGHT1_ID") &&
         configured(LIGHT2_ID, "YOUR_LIGHT2_ID") &&
         configured(FAN_ID, "YOUR_FAN_ID") &&
         strcmp(LIGHT1_ID, LIGHT2_ID) != 0 &&
         strcmp(LIGHT1_ID, FAN_ID) != 0 &&
         strcmp(LIGHT2_ID, FAN_ID) != 0;
}

void setupSinricPro() {
  SinricProSwitch &light1 = SinricPro[LIGHT1_ID];
  light1.onPowerState(onLight1PowerState);

  SinricProSwitch &light2 = SinricPro[LIGHT2_ID];
  light2.onPowerState(onLight2PowerState);

  SinricProSwitch &fan = SinricPro[FAN_ID];
  fan.onPowerState(onFanPowerState);

  SinricPro.begin(APP_KEY, APP_SECRET);
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY1, OUTPUT);
  pinMode(RELAY2, OUTPUT);
  pinMode(RELAY3, OUTPUT);

  // Keep all relays OFF at startup.
  digitalWrite(RELAY1, HIGH);
  digitalWrite(RELAY2, HIGH);
  digitalWrite(RELAY3, HIGH);

  configurationOK = validSettings();
  if (!configurationOK) {
    Serial.println("Check secrets.h: fill all fields and use three distinct switch IDs.");
    return;
  }
  Serial.println("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastAttempt = millis();
}

void loop() {
  if (!configurationOK) {
    delay(100);
    return;
  }
  const uint32_t now = millis();
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiUp) {
      wifiUp = false;
      lastAttempt = now;
      Serial.println("Wi-Fi lost. Relay outputs unchanged.");
    }
    if (now - lastAttempt >= 15000U) {
      lastAttempt = now;
      Serial.println("Retrying Wi-Fi");
      WiFi.reconnect();
    }
    delay(10);
    return;
  }
  if (!wifiUp) {
    wifiUp = true;
    Serial.println("Wi-Fi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    if (!cloudStarted) {
      setupSinricPro();
      cloudStarted = true;
    }
  }
  SinricPro.handle();
}
