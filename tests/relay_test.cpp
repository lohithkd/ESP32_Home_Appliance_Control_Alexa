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
void delay(int) { assert(false && "Unexpected Wi-Fi wait"); }
struct {
    void begin(int baud) { assert(baud == 115200); }
    void print(const char*) {}
    void println(const char* = "") {}
    void printf(const char*, const char*) {}
} Serial;
struct {
    void begin(const char*, const char*) { assert(levels == allOff); }
    int status() { return WL_CONNECTED; }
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
    void begin(const char*, const char*) { assert(devices.size() == 3); }
    int polls = 0;
    void handle() { ++polls; }
} SinricPro;

#include <firmware.ino>

int main() {
    setup();
    assert(levels == allOff);
    loop();
    assert(SinricPro.polls == 1);
    const String ids[] = {LIGHT1_ID, LIGHT2_ID, FAN_ID};
    const int pins[] = {5, 18, 4};
    // For every starting state, send each possible command twice.
    int checks = 0;
    for (int mask = 0; mask < 8; ++mask) {
        auto start = allOff;
        for (int i = 0; i < 3; ++i)
            if (mask & (1 << i)) start[pins[i]] = LOW;
        for (int i = 0; i < 3; ++i) {
            auto fn = SinricPro.devices.at(ids[i]).callback;
            assert(fn);
            for (bool on : {false, true}) {
                levels = start;
                auto expected = start;
                expected[pins[i]] = on ? LOW : HIGH;
                for (int repeat = 0; repeat < 2; ++repeat) {
                    bool requested = on;
                    assert(fn(ids[i], requested));
                    assert(requested == on && levels == expected);
                    ++checks;
                }
            }
        }
    }
    std::cout << "PASS: startup, polling and " << checks << " relay commands\n";
}
