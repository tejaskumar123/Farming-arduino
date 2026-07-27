#ifndef CONFIG_H
#define CONFIG_H

// ---------------------------------------------------------
// Smart Farm Irrigation - Configuration
// Edit this file for your field setup. Nothing else needs
// to change for a basic single-zone setup.
// ---------------------------------------------------------

// ---- Pin assignments (NodeMCU ESP8266, Dx labels) --------
#define PIN_SOIL_MOISTURE   A0   // analog, only one ADC pin on ESP8266
#define PIN_DHT             D4   // DHT22 data pin
#define PIN_RAIN_DIGITAL    D5   // rain sensor digital out (LOW = rain detected)
#define PIN_RELAY           D6   // relay IN pin, controls pump
// BH1750 light sensor uses I2C: D2 = SDA, D1 = SCL (fixed on NodeMCU)

#define DHTTYPE DHT22

// ---- Calibration ---------------------------------------------
// Raw ADC endpoints from calibration/soil_calibration.ino: dip the
// sensor in water for the wet point, leave it in open air (or bone
// dry soil) for the dry point. soilRawToPercent() maps between these.
#define SOIL_WET_POINT           300   // raw reading, fully wet
#define SOIL_DRY_POINT           800   // raw reading, fully dry

// ---- Thresholds --------------------------------------------
// Soil moisture: raw ADC reading, between SOIL_WET_POINT and
// SOIL_DRY_POINT above. CALIBRATE THIS for your own sensor and soil
// type using calibration/soil_calibration.ino.
#define SOIL_DRY_THRESHOLD      600   // above this = start irrigation
#define SOIL_WET_THRESHOLD      400   // below this = stop irrigation (hysteresis)

// Don't irrigate if it's currently raining, regardless of soil reading
#define SKIP_IRRIGATION_IF_RAINING true

// Safety cap: never run the pump longer than this in one go (ms)
#define MAX_PUMP_RUNTIME_MS      (5UL * 60UL * 1000UL)  // 5 minutes

// Minimum gap between two pump runs, to protect the pump and avoid
// waterlogging (ms)
#define MIN_PUMP_REST_MS         (30UL * 60UL * 1000UL) // 30 minutes

// How often to read sensors and log/upload (ms)
#define SENSOR_READ_INTERVAL_MS  (60UL * 1000UL)        // 1 minute

// ---- WiFi + ThingSpeak (optional cloud logging) -------------
// Leave WIFI_SSID empty to run fully offline (relay logic still works).
#define WIFI_SSID       "YOUR_WIFI_SSID"
#define WIFI_PASSWORD   "YOUR_WIFI_PASSWORD"

// Get a free channel + write API key at thingspeak.com
#define THINGSPEAK_API_KEY   "YOUR_THINGSPEAK_WRITE_API_KEY"
#define THINGSPEAK_SERVER    "api.thingspeak.com"

#endif // CONFIG_H
