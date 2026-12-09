# XBee S2C Configuration Summary & Pin Connections

## Table 1: Slave XBee (ATMega4808 / End Device) Settings
This module is configured as an End Device (`CE = 0`) with sleep enabled (`SM = 1` Pin Hibernate) and controlled via **Pin 9 (`Sleep_RQ`)** wired to **ATmega4808 `PD0`** (`XBEE_SLEEP_PIN`, active-high to sleep, driven `LOW` before sweep/transmission and `HIGH` after `Serial2.flush()` and `POST_TX_HOLD_MS` to sleep).

| Parameter | Setting | Key Purpose |
|---|---|---|
| Channel (`CH`) | `C` | Operating RF channel (matches Controller) |
| PAN ID (`ID`) | `1234` | Network identifier (matches Controller) |
| Destination Address High (`DH`) | `0` | High 32-bit destination address |
| Destination Address Low (`DL`) | `FFFF` | Low destination address |
| My Address (`MY`) | `0` | 16-bit source address |
| MAC Mode (`MM`) | `802.15.4 + MaxStream header no ACKS [3]` | MAC header and ACK mode |
| Coordinator Enable (`CE`) | `0` (`End Device [0]`) | Configures module as an End Device |
| Sleep Mode (`SM`) | `1` (`Pin Hibernate` / `Pin Sleep`) | Enables Pin 9 sleep control via `PD0` |
| Power Level (`PL`) | `Highest [4]` | Maximum RF transmit power |
| Power Mode (`PM`) | `Boost Mode Enabled [1]` | Enables receiver boost mode |
| Baud Rate (`BD`) | `3` (`9600 [3]`) | Matches ATmega4808 `Serial2` baud rate (`9600` baud) |
| Packetization Timeout (`RO`) | `0` | Character times before packetization |
| API Enable (`AP`) | `0` (`API disabled [0]`) | Transparent serial mode (`8N1`)

---

## Table 2: Master XBee (ESP32 / Controller) Settings
This module is configured as the **Controller / Coordinator (`CE = 1`)** with **No Sleep (`SM = 0`)** so it remains awake to trigger wake-ups and receive payloads from the ATmega4808 node.

| Parameter | Setting | Key Purpose |
|---|---|---|
| Channel (`CH`) | `C` | Operating RF channel (matches End Device) |
| PAN ID (`ID`) | `1234` | Network identifier (matches End Device) |
| Destination Address High (`DH`) | `0` | High 32-bit destination address |
| Destination Address Low (`DL`) | `FFFF` | Low destination address |
| My Address (`MY`) | `0` | 16-bit source address |
| MAC Mode (`MM`) | `802.15.4 + MaxStream header w/ACKS [0]` | MAC header and ACK mode |
| Coordinator Enable (`CE`) | `1` (`Coordinator [1]`) | Configures module as the Coordinator/Controller |
| Sleep Mode (`SM`) | `0` (`No Sleep [0]`) | Keeps Controller awake continuously |
| Power Level (`PL`) | `Highest [4]` | Maximum RF transmit power |
| Power Mode (`PM`) | `Boost Mode Disabled [0]` | Disables receiver boost mode on Controller |
| DIO0 Configuration (`D0`) | `DO Low [4]` | Sets `DIO0` to digital output low |
| Baud Rate (`BD`) | `3` (`9600 [3]`) | Matches ESP32 `Serial2` baud rate (`9600` baud) |
| Packetization Timeout (`RO`) | `3` | Character times before packetization |
| API Enable (`AP`) | `0` (`API disabled [0]`) | Transparent serial mode (`8N1`)

---

| Device | XBee Pin | Microcontroller Pin | Notes |
|---|---|---|---|
| ATMega4808 (Slave) | DIN (Pin 3) | `PF0` (`Serial2` TX2) | Data from ATmega4808 to XBee (`Serial2` @ 9600 baud) |
| ATMega4808 (Slave) | DOUT (Pin 2) | `PF1` (`Serial2` RX2) | Data from XBee to ATmega4808 (`Serial2` @ 9600 baud) |
| ATMega4808 (Slave) | Pin 9 (Sleep_RQ) | `PD0` (`XBEE_SLEEP_PIN`) | `LOW` = awake for sweep/TX; `HIGH` = sleep (`SM = 1`) |
| ESP32 (Master) | DIN (Pin 3) | `GPIO17` (`TXD2`) | Data from ESP32 to XBee (`Serial2` @ 9600 baud) |
| ESP32 (Master) | DOUT (Pin 2) | `GPIO16` (`RXD2`) | Data from XBee to ESP32 (`Serial2` @ 9600 baud) |
| ESP32 (Master) | VCC | `3.3V` | Power supply |
| ESP32 (Master) | GND | `GND` | Common ground
