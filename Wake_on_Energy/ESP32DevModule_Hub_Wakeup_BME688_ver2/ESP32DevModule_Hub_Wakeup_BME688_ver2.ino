// ESP32 Coordinator: Triggers Wake-Up TX on GPIO 4 every 60s and prints BME688 payload

#define RXD2 16
#define TXD2 17
#define WAKEUP_PIN 4

unsigned long lastTrigger = 0;
const unsigned long triggerInterval = 60000; // 60s allows a full 10-step AI gas cycle between reads
const unsigned long wakePulseMs     = 3000;  // > ~1s RC-WuTRX-915 ULP sample interval

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  pinMode(WAKEUP_PIN, OUTPUT);
  digitalWrite(WAKEUP_PIN, LOW);

  Serial.println("ESP32 XBee Coordinator Ready (BME688 AI Profile)...");
}

void loop() {
  // 1. Send 2000ms ULP-safe wake-up pulse on schedule
  if (millis() - lastTrigger >= triggerInterval) {
    lastTrigger = millis();
    Serial.println("Sending wake-up signal...");

    digitalWrite(WAKEUP_PIN, HIGH);
    delay(wakePulseMs);
    digitalWrite(WAKEUP_PIN, LOW);
  }

  // 2. Print full BME688 payload returned by ATmega4808 via XBee
  if (Serial2.available()) {
    String incoming = Serial2.readStringUntil('\n');
    incoming.trim();
    if (incoming.length() > 0) {
      Serial.print("BME688 Payload -> ");
      Serial.println(incoming);
    }
  }
}





