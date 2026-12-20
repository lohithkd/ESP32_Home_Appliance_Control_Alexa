# Contributing

## Reproduce a problem

First identify where the command stops. Does the ESP32 print an IP address? Does the switch work in Sinric Pro? Does the same command work in Alexa?

[Open an issue](https://github.com/lohithkd/ESP32_Home_Appliance_Control_Alexa/issues/new) with the board model, ESP32 core and SinricPro versions, relay trigger polarity, steps, expected result and observed result. Include only redacted serial output. Remove network details, device IDs and credentials.

## Bench checklist

Keep appliances disconnected. Use only the low-voltage control side and observe relay indicators. Stop if a relay energizes unexpectedly.

1. Build and upload the sketch with your own local `secrets.h`. Record the Arduino IDE version and board selection.
2. Observe startup and reset. Check for brief pulses before the sketch runs as well as the steady state after setup. Each indicator should be off after setup.
3. Open Serial Monitor at 115200 baud. Check for an IP address and confirm that all three switches appear online in Sinric Pro.
4. From Sinric Pro, run the sequence below. Check every indicator after each step.
5. Repeat the sequence by voice after linking Alexa. Report any difference between app and voice control.

| Command | Expected serial message | Indicators on afterwards |
| --- | --- | --- |
| Desk Light on | `Light 1: ON` | IN1 |
| Table Fan on | `Fan: ON` | IN1, IN3 |
| Room Light on | `Light 2: ON` | IN1, IN2, IN3 |
| Table Fan off | `Fan: OFF` | IN1, IN2 |
| Desk Light off | `Light 1: OFF` | IN2 |
| Room Light off | `Light 2: OFF` | None |

## Check a Wi-Fi outage

With loads disconnected, turn on the desk channel. Disable the test hotspot for at least 20 seconds. Check for the loss message followed by a retry. The desk indicator should remain on. Restore the hotspot, wait for an IP address and confirm that the dashboard can turn the desk channel off again. Record reconnect time and any unexpected output changes.

## Submit changes

- Keep each pull request focused. Explain the issue and how to reproduce the fix.
- Run `sh tests/run.sh` from the repository root. Include the result and list which hardware checks you performed or skipped.
- If the pin mapping changes, update the tests, README and setup guides together.
- Review `git diff --cached` before committing. Never include a configured header, firmware binary or unredacted portal screenshot. If a credential is published, revoke it with the provider immediately.
