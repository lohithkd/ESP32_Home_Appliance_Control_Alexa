#include "board.h"

int main() {
    ticks = UINT32_MAX - 1000;
    const uint32_t boot = ticks;
    setup();
#ifdef INVALID_SETTINGS
    loop();
    assert(!configurationOK && levels == allOff);
    assert(WiFi.starts == 0 && SinricPro.starts == 0 && SinricPro.polls == 0);
    std::cout << "PASS: invalid configuration blocked before network access\n";
    return 0;
#endif
    assert(WiFi.starts == 1 && SinricPro.starts == 0);
    ticks = boot + 14999U;
    loop();
    assert(WiFi.retries == 0);
    ticks = boot + 15000U;
    loop();
    loop();
    assert(WiFi.retries == 1 && SinricPro.polls == 0);
    WiFi.online = true;
    assert(levels == allOff);
    loop();
    assert(SinricPro.polls == 1);
    levels[5] = LOW;
    WiFi.online = false;
    loop();
    ticks += 15000;
    loop();
    assert(levels.at(5) == LOW && WiFi.retries == 2 && SinricPro.polls == 1);
    WiFi.online = true;
    loop();
    assert(SinricPro.starts == 1 && SinricPro.polls == 2 && levels.at(5) == LOW);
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
