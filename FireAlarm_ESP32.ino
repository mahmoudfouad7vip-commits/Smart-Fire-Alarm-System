#include "BluetoothSerial.h"
#include "DHT.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pins ----------
#define FLAME_PIN   27
#define MQ_PIN      34
#define BUZZER_PIN  25
#define DHT_PIN     4
#define DHT_TYPE    DHT11

// ---------- Thresholds ----------
#define GAS_THRESHOLD   1800
#define TEMP_THRESHOLD  25.0

BluetoothSerial SerialBT;
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long lastLcd = 0;
unsigned long lastSend = 0;
unsigned long lastDht = 0;

bool muted = false;
int previousAlarmCode = 0;

float temperature = 0;
float humidity = 0;

void setup() {

  Serial.begin(115200);

  pinMode(FLAME_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  analogReadResolution(12);

  dht.begin();

  Wire.begin(21, 22);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Fire Alarm");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  SerialBT.begin("FireAlarm_ESP32");

  Serial.println("Bluetooth Started");
  SerialBT.println("Fire Alarm System Connected");

  delay(1500);
}

void loop() {

  // ---------- Bluetooth Commands ----------

  if (SerialBT.available()) {

    String cmd = SerialBT.readStringUntil('\n');

    cmd.trim();
    cmd.toLowerCase();

    if (cmd == "mute") {

      muted = true;
      SerialBT.println("BUZZER MUTED");

    }

    else if (cmd == "unmute") {

      muted = false;
      SerialBT.println("BUZZER ENABLED");

    }

    else if (cmd == "status") {

      lastSend = 0;

    }
  }

  // ---------- DHT11 Reading ----------

  if (millis() - lastDht >= 2000) {

    lastDht = millis();

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t)) temperature = t;
    if (!isnan(h)) humidity = h;
  }

  // ---------- Sensors ----------

  bool flame = (digitalRead(FLAME_PIN) == LOW);

  int gas = analogRead(MQ_PIN);

  bool gasAlarm = gas > GAS_THRESHOLD;

  bool tempAlarm = temperature >= TEMP_THRESHOLD;

  bool danger = flame || gasAlarm || tempAlarm;

  // ---------- Alarm Code ----------

  int alarmCode = 0;

  if (flame) alarmCode |= 1;
  if (gasAlarm) alarmCode |= 2;
  if (tempAlarm) alarmCode |= 4;

  // ---------- Send Alarm to Phone ----------

  if (alarmCode != previousAlarmCode) {

    if (alarmCode != 0) {

      SerialBT.println();
      SerialBT.println("!!! FIRE ALARM WARNING !!!");

      if (flame)
        SerialBT.println("FIRE DETECTED!");

      if (gasAlarm)
        SerialBT.println("GAS LEAK DETECTED!");

      if (tempAlarm)
        SerialBT.println("HIGH TEMPERATURE!");

      SerialBT.println("CHECK THE ENVIRONMENT!");

    }

    else {

      SerialBT.println();
      SerialBT.println("SYSTEM SAFE");
      SerialBT.println("ALARM CLEARED");

    }

    previousAlarmCode = alarmCode;
  }

  // ---------- Buzzer ----------

  if (danger && !muted) {

    int interval = flame ? 150 : 400;

    digitalWrite(
      BUZZER_PIN,
      (millis() / interval) % 2
    );

  }

  else {

    digitalWrite(BUZZER_PIN, LOW);

  }

  // ---------- LCD ----------

  if (millis() - lastLcd >= 500) {

    lastLcd = millis();

    char l1[17];
    char l2[17];

    if (danger) {

      snprintf(l1, sizeof(l1), "!! DANGER !!");

      if (flame)
        snprintf(l2, sizeof(l2), "FIRE DETECTED");

      else if (gasAlarm)
        snprintf(l2, sizeof(l2), "GAS LEAK");

      else
        snprintf(l2, sizeof(l2), "HIGH TEMP");

    }

    else {

      snprintf(
        l1,
        sizeof(l1),
        "T:%.0fC H:%.0f%%",
        temperature,
        humidity
      );

      snprintf(
        l2,
        sizeof(l2),
        "Gas:%d SAFE",
        gas
      );

    }

    lcd.setCursor(0, 0);
    lcd.print("                ");
    lcd.setCursor(0, 0);
    lcd.print(l1);

    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(l2);
  }

  // ---------- Send Sensor Data ----------

  if (millis() - lastSend >= 1000) {

    lastSend = millis();

    String msg =
      "Temp: " + String(temperature, 1) +
      "C | Hum: " + String(humidity, 0) +
      "% | Gas: " + String(gas) +
      " | Flame: " + (flame ? "YES" : "NO");

    SerialBT.println(msg);
    Serial.println(msg);
  }
}
