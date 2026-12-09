# XBee S2C Configuration Summary & Pin Connections

## Table 1: Slave XBee (ATMega4808 / End Device) Settings
This module is configured as an End Device (`CE = 0`) with sleep enabled (`SM = 1` Pin Hibernate in firmware/XCTU, shown as `No Sleep [0]` in the screenshot) and controlled via **Pin 9 (`Sleep_RQ`)** wired to **ATmega4808 `PD0`** (`XBEE_SLEEP_PIN`, active-high to sleep, driven `LOW` before sweep/transmission and `HIGH` after `Serial2.flush()` and `POST_TX_HOLD_MS` to sleep).[cite: 8, 10, 11]

| Parameter                     | Screenshot / Configured Setting      | Notes / Key Purpose                                                        |
|-------------------------------|--------------------------------------|----------------------------------------------------------------------------|
| Channel (`CH`)                | `C`                                  | Operating RF channel (must match Controller).                              |
| PAN ID (`ID`)                 | `1234`                               | Network identifier (must match Controller).                                |
| Destination Address High (`DH`)| `0`                                 | High 32-bit destination address.                                           |
| Destination Address Low (`DL`)| `FFFF`                               | Broadcast / low destination address (screenshot shows `FFFF`).             |
| My Address (`MY`)             | `0`                                  | 16-bit source address (screenshot shows `0`).                              |
| MAC Mode (`MM`)               | `802.15.4 + MaxStream header no ACKS [3]` | MAC mode shown on End Device.                                         |
| Coordinator Enable (`CE`)     | `0` (`End Device [0]`)               | Confirms this module is an End Device, not the network coordinator.        |
| Sleep Mode (`SM`)             | `1` (`Pin Sleep`) / `0` (`No Sleep [0]` in screenshot) | Sleep enabled in firmware (`SM=1` via `PD0`); set `SM=1` in XCTU for hardware Pin Hibernate. |
| Power Level (`PL`)            | `Highest [4]`                        | Maximum RF transmit power.                                                 |
| Power Mode (`PM`)             | `Boost Mode Enabled [1]`             | Boost mode enabled on End Device.                                          |
| Baud Rate (`BD`)              | `3` (`9600 [3]`)                     | Matches ATmega4808 `Serial2` baud rate (`9600` baud).                      |
| Packetization Timeout (`RO`)  | `0`                                  | Character times before packetization (`0` in screenshot).                    |
| API Enable (`AP`)             | `0` (`API disabled [0]`)             | Transparent serial mode (`8N1`).                                           |[cite: 8, 10, 11]

---

## Table 2: Master XBee (ESP32 / Controller) Settings
This module is configured as the **Controller / Coordinator (`CE = 1`)** with **No Sleep (`SM = 0`)** so it remains awake to trigger wake-ups and receive payloads from the ATmega4808 node.[cite: 9, 10]

| Parameter                     | Screenshot / Configured Setting      | Notes / Key Purpose                                                        |
|-------------------------------|--------------------------------------|----------------------------------------------------------------------------|
| Channel (`CH`)                | `C`                                  | Operating RF channel (must match End Device).                              |
| PAN ID (`ID`)                 | `1234`                               | Network identifier (must match End Device).                                |
| Destination Address High (`DH`)| `0`                                 | High 32-bit destination address.                                           |
| Destination Address Low (`DL`)| `FFFF`                               | Low destination address (screenshot shows `FFFF`).                         |
| My Address (`MY`)             | `0`                                  | 16-bit source address (screenshot shows `0`).                              |
| MAC Mode (`MM`)               | `802.15.4 + MaxStream header w/ACKS [0]` | MAC mode shown on Controller.                                         |
| Coordinator Enable (`CE`)     | `1` (`Coordinator [1]`)              | Sets this module as the Controller/Coordinator.                            |
| Sleep Mode (`SM`)             | `0` (`No Sleep [0]`)                 | Keeps Controller awake for continuous listening and hub operation.         |
| Power Level (`PL`)            | `Highest [4]`                        | Maximum RF transmit power.                                                 |
| Power Mode (`PM`)             | `Boost Mode Disabled [0]`            | Boost mode disabled on Controller.                                         |
| DIO0 Configuration (`D0`)     | `DO Low [4]`                         | `DIO0` configured as digital output low.                                   |
| Baud Rate (`BD`)              | `3` (`9600 [3]`)                     | Matches ESP32 `Serial2` baud rate (`9600` baud).                           |
| Packetization Timeout (`RO`)  | `3`                                  | Packetization timeout (`3` character times in screenshot).                 |
| API Enable (`AP`)             | `0` (`API disabled [0]`)             | Transparent serial mode (`8N1`).                                           |[cite: 9, 10]

---

| Device              | XBee Pin         | Microcontroller Pin   | Notes                                                                    |
| ------------------- | ---------------- | --------------------- | ------------------------------------------------------------------------ |
| ATMega4808 (Slave)  | DIN (Pin 3)      | `PF0` (`Serial2` TX2) | Data from ATmega4808 to XBee (`Serial2` @ 9600 baud).                    |
| ATMega4808 (Slave)  | DOUT (Pin 2)     | `PF1` (`Serial2` RX2) | Data from XBee to ATmega4808 (`Serial2` @ 9600 baud).                    |
| ATMega4808 (Slave)  | Pin 9 (Sleep_RQ) | `PD0` (`XBEE_SLEEP_PIN`) | Controlled in firmware (`LOW` = awake for sweep/TX; `HIGH` = sleep with `SM=1`). |
| ESP32 (Master)      | DIN (Pin 3)      | `GPIO17` (`TXD2`)     | Data from ESP32 to XBee (`Serial2` @ 9600 baud).                         |
| ESP32 (Master)      | DOUT (Pin 2)     | `GPIO16` (`RXD2`)     | Data from XBee to ESP32 (`Serial2` @ 9600 baud).                         |
| ESP32 (Master)      | VCC              | `3.3V`                | Power supply.                                                            |
| ESP32 (Master)      | GND              | `GND`                 | Common ground.                                                           |[cite: 8, 9, 10, 11]
