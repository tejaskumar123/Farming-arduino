/*
  Smart Farm Irrigation - Main Sketch
  -----------------------------------
  Board: NodeMCU 1.0 (ESP-12E) or any ESP8266 dev board
  Reads: soil moisture, temperature/humidity (DHT22), rain, ambient light
  Controls: a relay switching a 12V DC water pump for drip irrigation
  Optionally uploads readings to ThingSpeak so the field can be checked
  from a phone.

  Wiring summary (see docs/wiring.md for full diagram):
    Soil moisture sensor  -> A0
    DHT22 data            -> D4
    Rain sensor digital   -> D5
    BH1750 SDA / SCL      -> D2 / D1  (I2C)
    Relay IN              -> D6

  Author: you :)
*/

#include <Wire.h>
#include <DHT.h>
#include <BH1750.h>
#include <ESP8266WiFi.h>
#include <WiFiClient.h>

#include "config.h"

DHT dht(PIN_DHT, DHTTYPE);
BH1750 lightMeter;
WiFiClient client;

bool wifiEnabled = false;
bool pumpRunning = false;
unsigned long pumpStartedAt = 0;
unsigned long pumpLastStoppedAt = 0;
unsigned long lastSensorRead = 0;

struct SensorReadings {
  int soilRaw;
  float soilPercent;
  float tempC;
  float humidity;
  bool isRaining;
  float luxLevel;
  bool valid;
};

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("\n[boot] Smart Farm Irrigation starting...");

  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, LOW);   // ensure pump is OFF on boot
  pinMode(PIN_RAIN_DIGITAL, INPUT);

  dht.begin();
  Wire.begin();  // D2/D1 default I2C pins on NodeMCU
  if (lightMeter.begin()) {
    Serial.println("[boot] BH1750 light sensor ready");
  } else {
    Serial.println("[boot] WARNING: BH1750 not found, check wiring");
  }

  connectWiFi();

  Serial.println("[boot] Setup complete\n");
}

void loop() {
  unsigned long now = millis();

  if (now - lastSensorRead >= SENSOR_READ_INTERVAL_MS || lastSensorRead == 0) {
    lastSensorRead = now;
    SensorReadings r = readAllSensors();
    if (r.valid) {
      printReadings(r);
      decideIrrigation(r);
      if (wifiEnabled) {
        uploadToThingSpeak(r);
      }
    } else {
      Serial.println("[sensor] readings invalid this cycle, skipping decision");
    }
  }

  // Safety: force pump off if it's been running too long
  if (pumpRunning && (millis() - pumpStartedAt > MAX_PUMP_RUNTIME_MS)) {
    Serial.println("[pump] max runtime reached, forcing OFF");
    stopPump();
  }

  delay(200);
}

// ---------------------------------------------------------
// Sensor reading
// ---------------------------------------------------------
SensorReadings readAllSensors() {
  SensorReadings r;
  r.valid = true;

  r.soilRaw = analogRead(PIN_SOIL_MOISTURE);
  r.soilPercent = soilRawToPercent(r.soilRaw);

  r.humidity = dht.readHumidity();
  r.tempC = dht.readTemperature();
  if (isnan(r.humidity) || isnan(r.tempC)) {
    Serial.println("[sensor] DHT22 read failed");
    r.valid = false;
  }

  // Rain sensor digital output is typically LOW when wet/rain detected
  r.isRaining = (digitalRead(PIN_RAIN_DIGITAL) == LOW);

  r.luxLevel = lightMeter.readLightLevel();

  return r;
}

float soilRawToPercent(int raw) {
  raw = constrain(raw, SOIL_WET_POINT, SOIL_DRY_POINT);
  float percent = 100.0 - (((float)(raw - SOIL_WET_POINT) / (SOIL_DRY_POINT - SOIL_WET_POINT)) * 100.0);
  return percent;
}

void printReadings(SensorReadings &r) {
  Serial.println("---- Sensor readings ----");
  Serial.printf("Soil moisture: %d raw (%.1f%% wet)\n", r.soilRaw, r.soilPercent);
  Serial.printf("Temperature:   %.1f C\n", r.tempC);
  Serial.printf("Humidity:      %.1f %%\n", r.humidity);
  Serial.printf("Rain:          %s\n", r.isRaining ? "YES" : "no");
  Serial.printf("Light:         %.1f lux\n", r.luxLevel);
  Serial.println("--------------------------");
}

// ---------------------------------------------------------
// Irrigation decision logic
// ---------------------------------------------------------
void decideIrrigation(SensorReadings &r) {
  if (r.isRaining && SKIP_IRRIGATION_IF_RAINING) {
    if (pumpRunning) {
      Serial.println("[pump] rain detected, stopping pump");
      stopPump();
    } else {
      Serial.println("[pump] rain detected, staying off");
    }
    return;
  }

  bool restPeriodOver = (millis() - pumpLastStoppedAt) > MIN_PUMP_REST_MS;

  if (!pumpRunning && r.soilRaw >= SOIL_DRY_THRESHOLD && restPeriodOver) {
    Serial.println("[pump] soil dry, starting irrigation");
    startPump();
  } else if (pumpRunning && r.soilRaw <= SOIL_WET_THRESHOLD) {
    Serial.println("[pump] soil sufficiently wet, stopping irrigation");
    stopPump();
  }
}

void startPump() {
  digitalWrite(PIN_RELAY, HIGH);
  pumpRunning = true;
  pumpStartedAt = millis();
}

void stopPump() {
  digitalWrite(PIN_RELAY, LOW);
  pumpRunning = false;
  pumpLastStoppedAt = millis();
}

// ---------------------------------------------------------
// WiFi + ThingSpeak (optional)
// ---------------------------------------------------------
void connectWiFi() {
  if (String(WIFI_SSID) == "YOUR_WIFI_SSID" || String(WIFI_SSID).length() == 0) {
    Serial.println("[wifi] no WiFi configured in config.h, running offline");
    wifiEnabled = false;
    return;
  }

  Serial.printf("[wifi] connecting to %s", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[wifi] connected, IP: " + WiFi.localIP().toString());
    wifiEnabled = true;
  } else {
    Serial.println("\n[wifi] failed to connect, continuing offline");
    wifiEnabled = false;
  }
}

void uploadToThingSpeak(SensorReadings &r) {
  if (!client.connect(THINGSPEAK_SERVER, 80)) {
    Serial.println("[thingspeak] connection failed");
    return;
  }

  String url = "/update?api_key=" + String(THINGSPEAK_API_KEY);
  url += "&field1=" + String(r.soilPercent, 1);
  url += "&field2=" + String(r.tempC, 1);
  url += "&field3=" + String(r.humidity, 1);
  url += "&field4=" + String(r.isRaining ? 1 : 0);
  url += "&field5=" + String(r.luxLevel, 1);
  url += "&field6=" + String(pumpRunning ? 1 : 0);

  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
               "Host: " + THINGSPEAK_SERVER + "\r\n" +
               "Connection: close\r\n\r\n");
  Serial.println("[thingspeak] data uploaded");
  client.stop();
}
