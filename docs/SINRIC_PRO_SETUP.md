# Set up Sinric Pro on the ESP32

**Guide 1 of 2** · [Project overview](../README.md) · [Arduino sketch](../ESP32_Alexa_Home_Automation/ESP32_Alexa_Home_Automation.ino) · [Next guide — Alexa](ALEXA_SETUP.md)

One ESP32 controls three relay channels. Sinric Pro gives each channel a name and a device ID so you can switch it independently. By the end of this guide, you should be able to operate each channel from the Sinric Pro dashboard and see the matching message in Serial Monitor.

> **Start with a bench test.** Leave the appliances and mains power disconnected. You can check the commands with just the USB-powered ESP32 and Serial Monitor. If a compatible relay board is connected, watch its channel indicators too.

## 1. Create three switches

1. Open the [Sinric Pro portal](https://portal.sinric.pro/). Sign in or create an account. Use this same account when you link Alexa.
2. Under **Devices**, select **Add Device**. Enter **Desk Light** as the name, add a short description and select **Switch** as the device type.
3. Complete the remaining prompts. You can leave notifications at their defaults. Select **Save**.
4. On the confirmation screen, copy the **Device ID**, **App Key** and **App Secret** to a private location.
5. Repeat for **Room Light** and **Table Fan**. Keep a record of which ID belongs to each name. If you already have these switches, reuse their IDs.

| Device name | Type | ID field in the sketch | ESP32 pin | Relay input |
| --- | --- | --- | --- | --- |
| Desk Light | Switch | `LIGHT1_ID` | GPIO 5 | IN1 |
| Room Light | Switch | `LIGHT2_ID` | GPIO 18 | IN2 |
| Table Fan | Switch | `FAN_ID` | GPIO 4 | IN3 |

Choose **Switch** for the fan too. The sketch uses `SinricProSwitch` for all three channels and supports only ON and OFF. These three entries use all three device slots on the [free plan](https://help.sinric.pro/pages/pricing).

## 2. Prepare Arduino IDE

1. In **Boards Manager**, install **esp32 by Espressif Systems** (3.x). If the package is missing, follow [Espressif’s installation guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) to add the board package URL.
2. In **Library Manager**, search for **SinricPro**, select **Install**, then choose **Install All** for dependencies. Check for **ArduinoJson** by Benoit Blanchon and **WebSockets** by Markus Sattler. The ESP32 board package provides `WiFi.h`.
3. Download the project using **Code → Download ZIP** on GitHub and extract it, or use your existing checkout. Copy the entire [ESP32_Alexa_Home_Automation folder](../ESP32_Alexa_Home_Automation) to a private location outside the repository. Open the copied `.ino` file in Arduino IDE.

## 3. Fill in the seven settings

Copy `secrets.example.h` to `secrets.h` in the sketch folder. Edit only the text **inside the double quotes** in `secrets.h`. Leave the GPIO definitions unchanged if you use the mapping above.

| Setting | What to enter |
| --- | --- |
| `WIFI_SSID` | Your ESP32’s Wi-Fi network name. For a classic ESP32 DevKit, use a 2.4 GHz network. |
| `WIFI_PASSWORD` | The password for that network |
| `APP_KEY` | The Sinric Pro App Key shared by the three switches |
| `APP_SECRET` | The matching Sinric Pro App Secret |
| `LIGHT1_ID` | Desk Light’s device ID |
| `LIGHT2_ID` | Room Light’s device ID |
| `FAN_ID` | Table Fan’s device ID |

The sketch calls `WiFi.begin(WIFI_SSID, WIFI_PASSWORD)` to join the network. It then calls `SinricPro.begin(APP_KEY, APP_SECRET)` to connect to Sinric Pro. The three IDs tell the library which function to call for each switch.

**Keep the configured sketch and compiled firmware private.** The values you enter are part of the firmware. Leave placeholders in GitHub and hide the values in screenshots. Your Amazon and Sinric Pro account passwords stay out of the sketch.

## 4. Upload and test each channel

1. Connect the ESP32 using a USB data cable. Select the correct board and port in Arduino IDE, then click **Upload**.
2. Open **Serial Monitor** at **115200 baud**. Press **EN** once if you missed the startup messages. Look for `Wi-Fi connected!` followed by an IP address.
3. Check the Sinric Pro dashboard for all three devices to come online. The IP address confirms Wi-Fi only. This sketch prints no separate Sinric Pro connection message.
4. Turn each switch on and back off in the dashboard, one at a time. Compare the output below.

| Switch | After ON | After OFF |
| --- | --- | --- |
| Desk Light | `Light 1: ON` | `Light 1: OFF` |
| Room Light | `Light 2: ON` | `Light 2: OFF` |
| Table Fan | `Fan: ON` | `Fan: OFF` |

The outputs are active-low. ON drives the selected pin `LOW` and OFF drives it `HIGH`. The serial message confirms the ESP32 processed the command. The sketch has no sensor to confirm that the appliance ran.

## If a test fails

| Symptom | Next check |
| --- | --- |
| The compiler cannot find `SinricPro.h` or `WebSocketsClient.h` | Check the [library installation steps](https://help.sinric.pro/pages/tutorials/general/install-sinricpro-library) and restart the build. |
| `Check secrets.h` | Fill every setting and give the three switches distinct IDs. Rebuild and upload. |
| `Retrying Wi-Fi` | Check the network name, password and Wi-Fi band. The sketch retries every 15 seconds. |
| You see an IP address but all devices stay offline | Check internet access and the matching App Key and App Secret. Upload again after editing the local copy. |
| Only one switch fails or the wrong serial message appears | Compare each ID with its device name in the portal. Check for duplicate IDs. |
| The serial message is correct but the wrong channel lights up | Compare the relay input labels with the GPIO table while the appliances remain disconnected. |

Once all six ON/OFF tests pass, leave the switches off and [link Amazon Alexa](ALEXA_SETUP.md).

[Official Sinric Pro switch tutorial](https://help.sinric.pro/pages/tutorials/switch/part-1) · [Sinric Pro Arduino SDK](https://github.com/sinricpro/esp8266-esp32-sdk)
