# Control the ESP32 switches with Amazon Alexa

**Guide 2 of 2** · [Sinric Pro setup](SINRIC_PRO_SETUP.md) · [Project overview](../README.md) · [Arduino sketch](../ESP32_Alexa_Home_Automation/ESP32_Alexa_Home_Automation.ino)

Start here once **Desk Light**, **Room Light** and **Table Fan** each respond in the Sinric Pro dashboard. Leave the appliances disconnected during testing. Keep the ESP32 powered and open Serial Monitor at **115200 baud**.

## 1. Check your Echo and Alexa app

1. Open the Amazon Alexa app and sign in with the Amazon account you use for your Echo.
2. If this is a new Echo Dot, plug it in. In the app, select **More → Add (+) → Device**, choose your Echo model and follow the Wi-Fi setup prompts. Skip this step if the Echo is already online.
3. Ask **“Alexa, what time is it?”** A spoken answer confirms the Echo can respond before you add the switches.

The Echo and ESP32 both need internet access for this voice-control path. They can use different Wi-Fi networks.

## 2. Link the Sinric Pro skill

The skill lets Alexa access devices in your Sinric Pro account. Check which devices that account contains before granting access.

1. In the Alexa app, open **Skills & Games**. Look under **More** if needed.
2. Search for **Sinric Pro** and open the official smart home skill.
3. Tap **Enable to Use**. If you have already linked the correct account, go straight to discovery.
4. On the Sinric Pro sign-in page, use the account that owns the three switches. Review the request, approve access and return to Alexa when linking succeeds.

**Which credentials go where?** Your Amazon login belongs in the Alexa app. Your Sinric Pro login goes on the account-linking page. The App Key and App Secret belong in the private ESP32 sketch. The sketch has no field for an Alexa access token or refresh token.

## 3. Discover and test the switches

1. Say **“Alexa, discover devices.”** You can also follow the discovery prompt after linking.
2. In the Alexa app, open **Devices** and look for **Desk Light**, **Room Light** and **Table Fan**. They were created as switches, so the fan may appear under switches.
3. Tap **Desk Light** on and off in the app. Check for `Light 1: ON` and `Light 1: OFF` in Serial Monitor. This tests the account link independently of voice recognition.
4. Try each pair of commands below. Use the names shown in your Alexa app if you chose different ones.

| Say ON | Say OFF | Expected response on the ESP32 |
| --- | --- | --- |
| “Alexa, turn on Desk Light.” | “Alexa, turn off Desk Light.” | GPIO 5 · `Light 1: ON` then `Light 1: OFF` |
| “Alexa, turn on Room Light.” | “Alexa, turn off Room Light.” | GPIO 18 · `Light 2: ON` then `Light 2: OFF` |
| “Alexa, turn on Table Fan.” | “Alexa, turn off Table Fan.” | GPIO 4 · `Fan: ON` then `Fan: OFF` |

Only the selected relay channel should change. The fan accepts power commands only. Speed and brightness commands are outside the capabilities of this sketch.

## Follow one command through the code

When you say **“Alexa, turn on Table Fan,”** Alexa uses the linked account to send a power request to Sinric Pro. The ESP32 processes incoming commands in `SinricPro.handle()`.

In [the sketch](../ESP32_Alexa_Home_Automation/ESP32_Alexa_Home_Automation.ino), these two lines associate the fan’s device ID with its power handler.

```cpp
SinricProSwitch &fan = SinricPro[FAN_ID];
fan.onPowerState(onFanPowerState);
```

For ON, `onFanPowerState()` receives `state = true`, sets `RELAY3` (GPIO 4) to `LOW` and prints `Fan: ON`. For OFF, it sets the pin to `HIGH` and prints `Fan: OFF`. It returns success after writing the pin, without measuring whether the fan is spinning.

## If Alexa does not respond as expected

| What you observe | What to try |
| --- | --- |
| The switch also fails in the Sinric Pro dashboard | Start with the [ESP32 and Sinric Pro checks](SINRIC_PRO_SETUP.md#if-a-test-fails). |
| The dashboard works, but Alexa finds no switches | Check that the skill is linked to the Sinric Pro account that owns the switches. Run discovery again. |
| A newly added switch is missing | Confirm it exists in the portal and repeat discovery. You can keep the existing account link. |
| Tapping the switch works, but speaking its name fails | Use the exact name in Alexa. Give devices and groups distinct names so Alexa can tell them apart. |
| The correct serial message appears but the wrong relay changes | Check the GPIO and relay mapping in the [project overview](../README.md#devices-and-gpio-connections). |

[Official Sinric Pro Alexa guide](https://help.sinric.pro/pages/alexa) · [Amazon Echo setup help](https://digprjsurvey.amazon.com/csad/help/node/TNXH2S950y7FAsCCJe)
