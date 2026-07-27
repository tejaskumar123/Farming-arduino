# Smart Farm Irrigation

Arduino/ESP8266-based automated irrigation system for small farms.
Reads soil moisture, temperature, humidity, rainfall, and light, then
automatically switches a water pump via relay — with optional cloud
logging to ThingSpeak so you can check the field from your phone.

## Hardware

- NodeMCU 1.0 (ESP8266) — or any ESP8266/ESP32 board with minor pin changes
- Capacitive soil moisture sensor
- DHT22 temperature/humidity sensor
- Rain sensor module (digital output)
- BH1750 ambient light sensor (I2C)
- 1-channel relay module
- 12V DC water pump (or your irrigation valve's rated voltage)
- Solar panel + TP4056 charging module + 18650 Li-ion cell (optional, for off-grid power)
- Waterproof enclosure

See [`docs/wiring.md`](docs/wiring.md) for the full pin map and power wiring.

## Repo structure

```
smart-farm-irrigation/
├── src/
│   └── smart_farm_irrigation.ino   # main sketch
├── include/
│   └── config.h                    # pins, thresholds, WiFi/ThingSpeak keys
├── calibration/
│   └── soil_calibration.ino        # run this first to calibrate your sensor
├── docs/
│   └── wiring.md
├── library_dependencies.txt
└── README.md
```

## Setup

1. Install the Arduino IDE and add ESP8266 board support (see
   [`library_dependencies.txt`](library_dependencies.txt)).
2. Wire everything per [`docs/wiring.md`](docs/wiring.md).
3. Upload `calibration/soil_calibration.ino` first, note your sensor's
   dry and wet raw readings.
4. Update `SOIL_WET_POINT` / `SOIL_DRY_POINT` in `config.h` with those
   numbers.
5. Copy `src/smart_farm_irrigation.ino` and `include/config.h` into the
   same sketch folder (Arduino IDE expects the `.ino` and any `.h` it
   includes to sit together) — or open this repo folder directly if
   using PlatformIO.
6. Edit `config.h`:
   - Set your soil moisture thresholds based on calibration
   - Optionally add WiFi credentials and a free ThingSpeak API key for
     remote monitoring — leave blank to run fully offline
7. Upload to the board and open Serial Monitor at 115200 baud to watch
   readings and pump decisions live.

## How the logic works

- Every minute (configurable), all sensors are read.
- If it's raining, the pump stays off / is stopped, regardless of soil
  reading — no point watering during rainfall.
- If soil crosses the "dry" threshold and the pump has rested long
  enough since its last run, irrigation starts.
- Once soil crosses the "wet" threshold, irrigation stops.
- A hard safety cap prevents the pump from ever running longer than 5
  minutes in one go, in case a sensor fails mid-run.
- If WiFi + ThingSpeak are configured, every reading is also pushed to
  your ThingSpeak channel for remote viewing.

## Notes from the field

- Waterproofing the enclosure matters more than any single component
  choice — a cheap box with silica gel packets saves more hardware
  than premium sensors.
- Capacitive soil sensors last far longer than resistive ones since
  there's no exposed metal corroding in wet soil.
- If your field is far from home WiFi range, consider swapping the
  ESP8266/WiFi block for a SIM800L GSM module instead.

## License

MIT — use, modify, and adapt freely for your own field.
