#include <Arduino.h>
#include <WiFi.h>
#include <SinricPro.h>
#include <SinricProSwitch.h>

// ---------- Wi-Fi credentials ----------
#define WIFI_SSID       "YOUR_WIFI_NAME"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"

// ---------- SinricPro credentials ----------
#define APP_KEY         "YOUR_SINRICPRO_APP_KEY"
#define APP_SECRET      "YOUR_SINRICPRO_APP_SECRET"

// Copy each Device ID from your SinricPro dashboard.
#define LIGHT1_ID       "YOUR_LIGHT_1_DEVICE_ID"
#define LIGHT2_ID       "YOUR_LIGHT_2_DEVICE_ID"
#define FAN_ID          "YOUR_FAN_DEVICE_ID"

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

void setupWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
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

  setupWiFi();
  setupSinricPro();
}

void loop() {
  SinricPro.handle();
}
