# ESP32 home automation with Amazon Alexa

Control two lights and a fan independently by voice. The ESP32 connects to Sinric Pro over Wi-Fi. When Alexa sends a power command, Sinric Pro calls the function for that device and the ESP32 switches the corresponding relay.

[Open the Arduino sketch](ESP32_Alexa_Home_Automation/ESP32_Alexa_Home_Automation.ino) · [Sinric Pro portal](https://portal.sinric.pro/) · [Alexa setup guide](https://help.sinric.pro/pages/alexa)

## Try the switches on a laptop

Use Git, a POSIX shell and a C++17 compiler on Linux, macOS or WSL. No board, credentials or cloud account needed. This demo calls the sketch's power handlers using simulated pins.

```sh
git clone https://github.com/lohithkd/ESP32_Home_Appliance_Control_Alexa.git
cd ESP32_Home_Appliance_Control_Alexa
sh tests/run.sh demo desk:on fan:on desk:off
```

```text
desk:on -> GPIO5=LOW GPIO18=HIGH GPIO4=HIGH
fan:on -> GPIO5=LOW GPIO18=HIGH GPIO4=LOW
desk:off -> GPIO5=HIGH GPIO18=HIGH GPIO4=LOW
```

The fan stays on when the desk light turns off. Try adding `room:on` or `fan:off` to the command. Every run starts with all outputs off.

## Step-by-step setup guides

1. [Set up Sinric Pro and the ESP32](docs/SINRIC_PRO_SETUP.md) to create the three switches, configure the sketch and test each relay channel.
2. [Link Amazon Alexa](docs/ALEXA_SETUP.md) to discover the switches, test voice commands and troubleshoot account linking.

## Devices and GPIO connections

| Example Alexa name | Sinric Pro ID in the sketch | Relay input | ESP32 GPIO | Example command |
| --- | --- | --- | --- | --- |
| Desk Light | `LIGHT1_ID` | IN1 | 5 | “Alexa, turn on Desk Light.” |
| Room Light | `LIGHT2_ID` | IN2 | 18 | “Alexa, turn off Room Light.” |
| Table Fan | `FAN_ID` | IN3 | 4 | “Alexa, turn on Table Fan.” |

All three channels support ON and OFF. The fan runs as a switch with no speed control. The names above are examples. Use the names you assign in Sinric Pro when speaking to Alexa.

## What you need

- An ESP32 development board with GPIO 5, 18 and 4 available, plus a USB data cable
- Three active-low relay channels compatible with 3.3 V control signals, a suitable power supply and jumper wires
- Wi-Fi with internet access, a Sinric Pro account and the Alexa app
- Arduino IDE with the ESP32 board package and the [SinricPro library](https://github.com/sinricpro/esp8266-esp32-sdk)

The firmware sets each relay output to `HIGH` (off) in `setup()` before connecting to Wi-Fi. A command to turn a device on sets its output to `LOW`.

> **Bench testing**  
> Check your relay module's input voltage and trigger polarity before connecting it. Test the relay indicators with the appliances disconnected. The table covers the low-voltage control inputs only. Leave mains wiring to a qualified electrician.

## Set up the ESP32

1. In the [Sinric Pro portal](https://portal.sinric.pro/), create three devices of type **Switch**. Give each one a distinct name and copy its device ID. Use the same app key and app secret for all three.
2. In Arduino IDE, install **esp32 by Espressif Systems** (3.x) from Boards Manager. In Library Manager, install **SinricPro** and its dependencies **ArduinoJson** and **WebSockets**.
3. Inside `ESP32_Alexa_Home_Automation`, copy [secrets.example.h](ESP32_Alexa_Home_Automation/secrets.example.h) to `secrets.h`. Keep both files beside the sketch. Git ignores the local copy.
4. Fill in the seven values in `secrets.h` using the table below. Open the [sketch](ESP32_Alexa_Home_Automation/ESP32_Alexa_Home_Automation.ino) in Arduino IDE. Never share the local header or compiled firmware.
5. Select your ESP32 board and port, then upload the sketch. Open Serial Monitor at **115200 baud**. After the ESP32 joins Wi-Fi, it prints its IP address.
6. Switch each device on and off from Sinric Pro. Check that only the intended relay responds before linking Alexa.

| Setting | Value to enter in your local copy |
| --- | --- |
| `WIFI_SSID`, `WIFI_PASSWORD` | Wi-Fi network name and password |
| `APP_KEY`, `APP_SECRET` | Sinric Pro application credentials |
| `LIGHT1_ID`, `LIGHT2_ID`, `FAN_ID` | The three unique switch IDs, in the order shown above |

## Link Amazon Alexa

In the Alexa app, open **Skills & Games**, search for **Sinric Pro** and enable the skill. Sign in to the same Sinric Pro account. Say “Alexa, discover devices,” then check that the three switches appear under **Devices**.

Try “Alexa, turn on Desk Light.” With the example mapping, Serial Monitor should print `Light 1: ON` and GPIO 5 should go low. Turning it off should print `Light 1: OFF` and return GPIO 5 to high.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| `Check secrets.h` | Replace every placeholder, use a password-protected network and check that all three IDs are distinct. |
| `Retrying Wi-Fi` | Check the network name and password. The sketch requests a reconnect every 15 seconds while offline. |
| Wi-Fi connects but the switches stay offline | Verify internet access and the app key, app secret and device IDs in the local copy. |
| Alexa switches the wrong relay | Match each device ID to its GPIO in the first table. Check the relay inputs with the loads disconnected. |
| Sinric Pro works but Alexa cannot find a switch | Check the account linked to the Alexa skill and repeat discovery. |

**If Wi-Fi drops**, the sketch retains the last commanded outputs. A running fan can stay on while voice control is unavailable. The sketch resumes polling Sinric Pro when Wi-Fi returns. Verify the actual device state after reconnecting.

## Test without a board

Run this command from the repository root with a POSIX shell and a C++17 compiler (Linux, macOS or WSL).

```sh
sh tests/run.sh
```

First result

```text
PASS: startup, polling and 96 relay commands
```

The [test](tests/relay_test.cpp) runs the sketch with simulated GPIO, Wi-Fi and Sinric Pro interfaces. It checks that all outputs are off before Wi-Fi starts, then sends ON and OFF twice to each switch from all eight relay combinations. Each command must leave the other two outputs unchanged. The suite also checks retry timing across timer rollover, disconnect and reconnect behaviour, unchanged placeholders and duplicate IDs. The test uses dummy credentials.

For the real ESP32 build, relay indicators and Alexa checks, follow the [bench checklist](CONTRIBUTING.md#bench-checklist). The simulation cannot check library compatibility, network access or electrical behaviour during reset.

## Project history

The original 2024 demonstration controlled a fan with Alexa. The sketch in this repository uses Sinric Pro for two lights and a fan. The original fan-only firmware is unavailable.

## Contributing and licence

See [CONTRIBUTING.md](CONTRIBUTING.md) for bug reports and testing. Original project code and documentation are available under the [MIT licence](LICENSE). External libraries and services retain their own terms.
