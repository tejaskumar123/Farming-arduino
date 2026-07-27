/*
  Soil Moisture Calibration
  --------------------------
  Every capacitive/resistive soil sensor reads slightly differently.
  Run this sketch BEFORE using the main sketch, and update
  soilRawToPercent() in smart_farm_irrigation.ino with your numbers.

  Steps:
    1. Upload this sketch, open Serial Monitor at 115200 baud.
    2. Hold the sensor in open air (completely dry) - note the raw value.
    3. Dip the sensor in a glass of water (fully wet) - note the raw value.
    4. Push the sensor into your actual field soil at a few points and
       compare - this tells you where "dry enough to irrigate" sits
       for your soil type.
*/

#define PIN_SOIL_MOISTURE A0

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("Soil moisture calibration - reading every 1s");
  Serial.println("Try: open air, then water, then actual soil");
}

void loop() {
  int raw = analogRead(PIN_SOIL_MOISTURE);
  Serial.printf("raw = %d\n", raw);
  delay(1000);
}
