// ATmega4808 @ 3.3V + Pimoroni BME688 (I2C: PA2=SDA, PA3=SCL)
// Wake-Up: RadioControlli RC-WuTRX-915 on PC2 (CHANGE) | LED: PC3 | XBee: Serial2 (PF0/PF1)

#include <Wire.h>
#include <avr/sleep.h>
#include "bme68xLibrary.h"

#define BME688_ADDR 0x76   // Pimoroni default is 0x76 (change to 0x77 if ADDR trace is cut)

const byte WAKEUP_PIN = PIN_PC2; // Asynchronous interrupt capable in PWR_DOWN
const byte LED_PIN    = PIN_PC3;

// Wired on schematic: U1 PD0 -> U2 (XBee S2C) pin 9 (dtr/Dio8/SleepRq)
// XBee S2C configured with SM=1 (Pin Sleep) in XCTU
const byte XBEE_SLEEP_PIN = PIN_PD0;
const bool USE_XBEE_PIN_SLEEP = true;
const bool XBEE_SLEEP_ACTIVE_HIGH = true;

// Timing for once/twice-per-hour operation:
// Collect for 14.5s on wake so G0..G9 populate reliably, then allow 500ms after
// Serial2.flush() for XBee RF transmission before entering sleep.
const unsigned long SWEEP_COLLECT_MS = 14500;
const unsigned long POST_TX_HOLD_MS  = 500;

Bme68x bme;

// Bosch Standard AI Gas Scanner Heater Profile (10 steps, ~10.8s full cycle)
uint16_t tempProf[10] = { 320, 100, 100, 100, 200, 200, 200, 320, 320, 320 };
uint16_t mulProf[10]  = {   5,   2,  10,  30,   5,   5,   5,   5,   5,   5 }; // x 140ms

float latestTemp  = 0.0;
float latestPress = 0.0;
float latestHum   = 0.0;
float gasReadings[10] = {0};

volatile bool wakeupFlag = false;
unsigned long wakeCount = 0;

void onWakeup() {
  wakeupFlag = true;
  digitalWrite(LED_PIN, HIGH); // Immediate hardware proof ISR fired on wake
}

void setXbeeSleep(bool asleep) {
  if (!USE_XBEE_PIN_SLEEP) return;
  pinMode(XBEE_SLEEP_PIN, OUTPUT);
  uint8_t level = asleep
    ? (XBEE_SLEEP_ACTIVE_HIGH ? HIGH : LOW)
    : (XBEE_SLEEP_ACTIVE_HIGH ? LOW : HIGH);
  digitalWrite(XBEE_SLEEP_PIN, level);
}

void harvestBme688() {
  if (!bme.fetchData()) return;

  bme68xData data;
  uint8_t nFields = 0;
  do {
    nFields = bme.getData(data);
    if (data.status & BME68X_NEW_DATA_MSK) {
      latestTemp  = data.temperature;
      latestPress = data.pressure / 100.0; // Pa -> hPa
      latestHum   = data.humidity;

      if (data.gas_index < 10) {
        gasReadings[data.gas_index] = data.gas_resistance; // Ohms
      }
    }
  } while (nFields > 0);
}

void collectSweepAfterWake() {
  for (uint8_t i = 0; i < 10; i++) {
    gasReadings[i] = 0.0;
  }

  unsigned long startMs = millis();
  while ((millis() - startMs) < SWEEP_COLLECT_MS) {
    harvestBme688();
    delay(25);
  }
}

void sendFullPayload() {
  wakeCount++;

  Serial2.print("CNT:");
  Serial2.print(wakeCount);
  Serial2.print(",T:");
  Serial2.print(latestTemp, 2);
  Serial2.print(",P:");
  Serial2.print(latestPress, 2);
  Serial2.print(",H:");
  Serial2.print(latestHum, 2);

  for (uint8_t i = 0; i < 10; i++) {
    Serial2.print(",G");
    Serial2.print(i);
    Serial2.print(":");
    Serial2.print(gasReadings[i], 0);
  }
  Serial2.println();
  Serial2.flush();
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  pinMode(WAKEUP_PIN, INPUT);
  pinMode(XBEE_SLEEP_PIN, INPUT);

  Serial2.begin(9600); // XBee on PF0 (TX2) / PF1 (RX2)
  Wire.begin();
  Wire.setClock(100000); // 100kHz I2C for reliable Pimoroni level-shifter operation

  bme.begin(BME688_ADDR, Wire);
  if (bme.checkStatus() == BME68X_ERROR) {
    Serial2.println("ERR: BME688 not found at 0x76");
    while (1) {
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
      delay(150);
    }
  }

  bme.setTPH(BME68X_OS_2X, BME68X_OS_16X, BME68X_OS_1X);
  bme.setFilter(BME68X_FILTER_OFF);
  bme.setHeaterProf(tempProf, mulProf, 140, 10);
  bme.setOpMode(BME68X_SLEEP_MODE); // Keep BME688 asleep until a wake cycle runs

  digitalWrite(LED_PIN, HIGH);
  delay(200);
  digitalWrite(LED_PIN, LOW);

  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();

  // RC-WuTRX-915 wake output toggles on each wake in ULP mode
  attachInterrupt(digitalPinToInterrupt(WAKEUP_PIN), onWakeup, CHANGE);
}

void loop() {
  if (wakeupFlag) {
    wakeupFlag = false;
    setXbeeSleep(false);
    digitalWrite(LED_PIN, HIGH);

    bme.setOpMode(BME68X_PARALLEL_MODE);
    collectSweepAfterWake();
    sendFullPayload();

    delay(POST_TX_HOLD_MS);
    bme.setOpMode(BME68X_SLEEP_MODE);
    delay(20);
    digitalWrite(LED_PIN, LOW);
  }

  bme.setOpMode(BME68X_SLEEP_MODE);
  Serial2.flush();
  setXbeeSleep(true);
  sleep_cpu();
}

