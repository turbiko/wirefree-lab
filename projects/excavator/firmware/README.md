# Excavator firmware — ESP-NOW connectivity

WireFree Lab | Baseline v0.1 | 2026-12-18

## Objective and status

Replace a wired toy controller with a direct encrypted wireless link. The initial combined sketch was compiled, uploaded and tested on two XIAO ESP32-C6 boards. Serial logs confirmed TX packet queuing and RX reception. This directory separates that baseline into two sketches; the separated sketches still require compilation and hardware regression testing.

## Hardware and configuration

| Parameter | TX | RX |
|---|---|---|
| Board | XIAO ESP32-C6 | XIAO ESP32-C6 |
| Wi-Fi STA MAC | `90:64:9B:AB:3F:6C` | `10:BD:A3:B0:DC:70` |
| Observed USB port | `/dev/ttyACM0` | `/dev/ttyACM1` |
| CPU / flash | 160 MHz / 4 MiB | 160 MHz / 4 MiB |
| Radio | ESP-NOW, channel 6 | ESP-NOW, channel 6 |
| Power | USB | USB |

Each board uses its internal antenna (GPIO3 LOW, GPIO14 LOW). No access point or router is required. Connect an external LED on each board:

```text
D2 ---- 330 ohm ---- LED anode (+)
                     LED cathode (-) ---- GND
```

TX queues one packet every five seconds and lights its LED for 500 ms. RX blinks three times, 200 ms on and 200 ms off. LED behavior was specified but not independently confirmed in the recorded test.

## Development environment

The original test used Ubuntu Desktop 26 LTS, Arduino IDE 2.3.11 and Arduino ESP32 Core 4.0.0. Install the IDE from https://www.arduino.cc/en/software/ and add this Boards Manager URL:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

Install the Espressif ESP32 board package. Select XIAO_ESP32C6, enable USB CDC on boot and use 115200 baud. On Ubuntu, install `picocom` and ensure your user belongs to `dialout` (log out and back in after changing membership).

```bash
sudo apt install picocom
sudo usermod -aG dialout "$USER"
ls -l /dev/serial/by-id/
```

The original AppImage needed an application-specific AppArmor user namespace profile on the ThinkBook. Do not disable AppArmor globally. This workaround is only needed if the sandbox startup error occurs.

## Encryption keys

ESP-NOW encrypted unicast uses a 16-byte PMK and a 16-byte LMK. Both boards must use the same pair for this experiment. Keep keys out of Git. The repository's `secrets.h` ignore rule applies to both sketch directories.

From this firmware directory, reuse the original keys if available locally:

```bash
install -m 600 ~/Arduino/espnow_secure/secrets.h tx/secrets.h
install -m 600 tx/secrets.h rx/secrets.h
```

For a new installation only, generate a fresh pair (do not overwrite existing keys accidentally):

```bash
umask 077
(
  set -o noclobber
  python3 - <<'PY' > tx/secrets.h
import secrets
print('#pragma once\n#include <stdint.h>')
for name in ('PMK', 'LMK'):
    values = ', '.join(f'0x{b:02X}' for b in secrets.token_bytes(16))
    print(f'static const uint8_t {name}[16] = {{{values}}};')
PY
) && install -m 600 tx/secrets.h rx/secrets.h
```

Verify `git check-ignore -v tx/secrets.h rx/secrets.h` before staging. Never publish keys or firmware binaries containing keys. Changing keys requires reflashing both devices.

## Protocol

Encrypted unicast, Wi-Fi station interface, fixed channel 6, eight-byte payload:

| Offset | Type | Field |
|---|---|---|
| 0 | uint32_t | sequence |
| 4 | uint32_t | sender uptime in milliseconds |

Both ESP32-C6 devices use the same native little-endian layout. RX checks sender MAC and packet length. This baseline does not yet validate sequence values or acknowledge packets at application level.

## Build and upload

1. Open `tx/tx.ino` in Arduino IDE. Select the TX board and port, Verify and Upload.
2. Open `rx/rx.ino` in Arduino IDE. Select the RX board and port, Verify and Upload.
3. Close Arduino Serial Monitor before opening picocom.
4. Open two terminals using the persistent device paths below.

```bash
# TX
picocom -b 115200 /dev/serial/by-id/usb-Espressif_USB_JTAG_serial_debug_unit_90:64:9B:AB:3F:6C-if00
# RX (separate terminal)
picocom -b 115200 /dev/serial/by-id/usb-Espressif_USB_JTAG_serial_debug_unit_10:BD:A3:B0:DC:70-if00
```

Exit picocom with Ctrl+A then Ctrl+X. If ports are busy, close Arduino Serial Monitor and inspect `sudo fuser -v /dev/ttyACM0 /dev/ttyACM1`. USB port numbers may change. The original TX staircase output was caused by LF-only logging; the separated sketches use CRLF.

## Recorded test results

Original TX log included `TX: packet #128 queued` through `TX: packet #148 queued`. RX repeatedly printed `RX: packet received`. This establishes successful communication, not zero packet loss. `esp_now_send()` success indicates queue acceptance, not delivery.

## Regression and next steps

- Compile and flash both separated sketches; confirm matching MAC addresses and expected logs.
- Verify both external LEDs.
- Test an incorrect LMK on RX only, then restore the original key and verify recovery.
- Add application ACK, sequence validation and communication metrics.
- Add channel failover (6, 1, 11) and motor failsafe before motor integration.

The current RX notification is a single atomic flag, not a packet queue. LED delays are blocking; suitable only for this low-rate test. No motor control is implemented. Keys are embedded in firmware without additional flash protection. The shared WireFree library is intentionally deferred until the separated baseline is tested.

## References

- https://docs.espressif.com/projects/esp-idf/en/stable/esp32c6/api-reference/network/esp_now.html
- https://wiki.seeedstudio.com/xiao_esp32c6_getting_started/
