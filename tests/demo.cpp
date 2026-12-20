#include "board.h"

int main(int argc, char** argv) {
    setup();
    WiFi.online = true;
    loop();
    const std::map<String, String> ids = {
        {"desk", LIGHT1_ID}, {"room", LIGHT2_ID}, {"fan", FAN_ID}
    };
    if (argc < 2) {
        std::cerr << "Example: sh tests/run.sh demo desk:on fan:on desk:off\n";
        return 2;
    }
    for (int i = 1; i < argc; ++i) {
        const String cmd = argv[i];
        const auto pos = cmd.find(':');
        const auto device = ids.find(cmd.substr(0, pos));
        const String action = pos == String::npos ? "" : cmd.substr(pos + 1);
        if (device == ids.end() || (action != "on" && action != "off")) {
            std::cerr << "Use desk, room or fan followed by :on or :off\n";
            return 2;
        }
        bool on = action == "on";
        const auto& id = device->second;
        if (!SinricPro.devices.at(id).callback(id, on)) return 1;
        std::cout << cmd << " ->";
        for (int pin : {5, 18, 4})
            std::cout << " GPIO" << pin << "=" << (levels.at(pin) == LOW ? "LOW" : "HIGH");
        std::cout << '\n';
    }
}
