#include <stdint.h>
#pragma once
// Exercise the real sketch against small stand-ins for Arduino and Sinric Pro.
#include <cassert>
#include <iostream>
#include <map>
#include <string>

using String = std::string;
constexpr int HIGH = 1, LOW = 0, OUTPUT = 3, WL_CONNECTED = 3;
std::map<int, int> modes, levels;
const std::map<int, int> allOff{{5, HIGH}, {18, HIGH}, {4, HIGH}};
void pinMode(int pin, int mode) { modes[pin] = mode; }
void digitalWrite(int pin, int level) {
    assert(modes.at(pin) == OUTPUT);
    levels[pin] = level;
}
uint32_t ticks = 0;
uint32_t millis() { return ticks; }
void delay(int ms) { ticks += ms; }
struct {
    void begin(int baud) { assert(baud == 115200); }
    void print(const char*) {}
    void println(const char* = "") {}
    void printf(const char*, const char*) {}
} Serial;
struct {
    int starts = 0, retries = 0;
    bool online = false;
    void begin(const char*, const char*) { ++starts; assert(levels == allOff); }
    void reconnect() { ++retries; }
    int status() { return online ? WL_CONNECTED : 0; }
    const char* localIP() { return "192.0.2.1"; }
} WiFi;

struct SinricProSwitch {
    using Callback = bool (*)(const String&, bool&);
    Callback callback = nullptr;
    void onPowerState(Callback fn) { callback = fn; }
};
struct {
    std::map<String, SinricProSwitch> devices;
    SinricProSwitch& operator[](const String& id) { return devices[id]; }
    void begin(const char*, const char*) { ++starts; assert(devices.size() == 3); }
    int starts = 0, polls = 0;
    void handle() { ++polls; }
} SinricPro;

#include <firmware.ino>

