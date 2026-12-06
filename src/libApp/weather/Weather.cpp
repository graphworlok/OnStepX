// -----------------------------------------------------------------------------------------------------------------------------
// Weather related functions

#include "Weather.h"

#include "../../lib/tasks/OnTask.h"

extern bool xBusy;

#if WEATHER == BME280 || WEATHER == BME280_0x76 || WEATHER == BME280_SPI
  #include <Adafruit_BME280.h>          // https://github.com/adafruit/Adafruit_BME280_Library
                                        // and https://github.com/adafruit/Adafruit_Sensor
  #if WEATHER == BME280
    #define BME_ADDRESS 0x77
    Adafruit_BME280 bmx;
  #elif WEATHER == BME280_0x76
    #define BME_ADDRESS 0x76
    Adafruit_BME280 bmx;
  #elif WEATHER == BME280_SPI && defined(SSPI_SHARED)
    Adafruit_BME280 bmx(BMx280_CS_PIN, SSPI_MOSI, SSPI_MISO, SSPI_SCK); // software SPI
  #elif WEATHER == BME280_SPI
    Adafruit_BME280 bmx(BMx280_CS_PIN); // hardware SPI
  #endif
#endif

// BMP280 is the BME280 without humidity 
#if WEATHER == BMP280 || WEATHER == BMP280_0x76 || WEATHER == BMP280_SPI
  #include <Adafruit_BMP280.h>          // https://github.com/adafruit/Adafruit_BMP280_Library
                                        // and https://github.com/adafruit/Adafruit_Sensor
  #if WEATHER == BMP280
    #define BMP_ADDRESS 0x77
    Adafruit_BMP280 bmx(&HAL_WIRE);
  #elif WEATHER == BMP280_0x76
    #define BMP_ADDRESS 0x76
    Adafruit_BMP280 bmx(&HAL_WIRE);
  #elif WEATHER == BMP280_SPI
    Adafruit_BMP280 bmx(BMx280_CS_PIN); // hardware SPI
  #endif
#endif

// Sensirion SHT4x (SHT40/SHT41/SHT45): temperature and humidity only, no library needed
#if WEATHER == SHT4X || WEATHER == SHT4X_0x45
  #if WEATHER == SHT4X_0x45
    #define SHT_ADDRESS 0x45
  #else
    #define SHT_ADDRESS 0x44
  #endif
  #define SHT_CMD_MEASURE_HIGH 0xFD     // high repeatability measurement, ready after 8.3ms
  #define SHT_CMD_SOFT_RESET   0x94

  static bool shtCommand(uint8_t cmd) {
    HAL_WIRE.beginTransmission(SHT_ADDRESS);
    HAL_WIRE.write(cmd);
    return HAL_WIRE.endTransmission() == 0;
  }

  // CRC-8, polynomial 0x31, init 0xFF (Sensirion)
  static uint8_t shtCrc(const uint8_t *data) {
    uint8_t crc = 0xFF;
    for (int i = 0; i < 2; i++) {
      crc ^= data[i];
      for (int b = 0; b < 8; b++) crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
    }
    return crc;
  }

  // read the result of the last measurement command, false on a bus or CRC error
  static bool shtRead(float *t, float *h) {
    uint8_t d[6];
    if (HAL_WIRE.requestFrom((uint8_t)SHT_ADDRESS, (uint8_t)6) != 6) return false;
    for (int i = 0; i < 6; i++) d[i] = HAL_WIRE.read();
    if (shtCrc(&d[0]) != d[2] || shtCrc(&d[3]) != d[5]) return false;
    *t = -45.0F + 175.0F*(float)((d[0] << 8) | d[1])/65535.0F;
    *h = -6.0F + 125.0F*(float)((d[3] << 8) | d[4])/65535.0F;
    *h = constrain(*h, 0.0F, 100.0F);  // per datasheet, out of range values are clipped
    return true;
  }
#endif

void weatherPollWrapper() { weather.poll(); }

bool Weather::init() {
  #if WEATHER != OFF
    success = false;
    #if WEATHER == BME280 || WEATHER == BME280_0x76
      if (bmx.begin(BME_ADDRESS, &HAL_WIRE)) {
        bmx.setSampling(Adafruit_BME280::MODE_FORCED, Adafruit_BME280::SAMPLING_X1, Adafruit_BME280::SAMPLING_X1, Adafruit_BME280::SAMPLING_X1, Adafruit_BME280::FILTER_OFF);
        weatherSensor = WS_BME280; success = true;
      } else { DF("WRN: Weather.init(), BME280 (I2C 0x"); if (DEBUG != OFF) SERIAL_DEBUG.print(BME_ADDRESS, HEX); DLF(") not found"); }
    #elif WEATHER == BMP280 || WEATHER == BMP280_0x76
      if (bmx.begin(BMP_ADDRESS)) {
        bmx.setSampling(Adafruit_BMP280::MODE_FORCED, Adafruit_BMP280::SAMPLING_X1, Adafruit_BMP280::SAMPLING_X1, Adafruit_BMP280::FILTER_OFF);
        weatherSensor = WS_BMP280; success = true;
      } else { DF("WRN: Weather.init(), BMP280 (I2C 0x"); if (DEBUG != OFF) SERIAL_DEBUG.print(BMP_ADDRESS, HEX); DLF(") not found"); }
    #elif WEATHER == BME280_SPI
      if (bmx.begin()) {
        bmx.setSampling(Adafruit_BME280::MODE_FORCED, Adafruit_BME280::SAMPLING_X1, Adafruit_BME280::SAMPLING_X1, Adafruit_BME280::SAMPLING_X1, Adafruit_BME280::FILTER_OFF);
        weatherSensor = WS_BME280; success = true;
      } else { DLF("WRN: Weather.init(), BME280 (SPI) not found"); }
    #elif WEATHER == SHT4X || WEATHER == SHT4X_0x45
      HAL_WIRE.begin();
      HAL_WIRE_SET_CLOCK();
      if (shtCommand(SHT_CMD_SOFT_RESET)) {
        delay(2);
        if (shtCommand(SHT_CMD_MEASURE_HIGH)) { weatherSensor = WS_SHT4X; success = true; }
      }
      if (!success) { DF("WRN: Weather.init(), SHT4x (I2C 0x"); if (DEBUG != OFF) SERIAL_DEBUG.print(SHT_ADDRESS, HEX); DLF(") not found"); }
    #elif WEATHER == BMP280_SPI
      if (bmx.begin()) {
        bmx.setSampling(Adafruit_BMP280::MODE_FORCED, Adafruit_BMP280::SAMPLING_X1, Adafruit_BMP280::SAMPLING_X1, Adafruit_BMP280::FILTER_OFF);
        weatherSensor = WS_BMP280; success = true;
      } else { DLF("WRN: Weather.init(), BMP280 (SPI) not found"); }
    #else
      #error "Configuration: Setting WEATHER unknown sensor value!"
    #endif

    // follow any I2C device in-library init with a reset of the I2C bus speed
    #if WEATHER == BME280 || WEATHER == BME280_0x76 || WEATHER == BMP280_0x76 || WEATHER == BMP280
      #ifdef HAL_WIRE_RESET_AFTER_CONNECT
        HAL_WIRE.end();
        HAL_WIRE.begin();
        HAL_WIRE_SET_CLOCK();
      #endif
    #endif

    if (success) {
      VF("MSG: Weather, start weather monitor task (rate 5000ms priority 7)... ");
      if (tasks.add(1000, 0, true, 7, weatherPollWrapper, "WeaPoll")) { VLF("success"); } else { VLF("FAILED!"); }
    }
  #else
    success = true;
  #endif
  return success;
}

// poll the weather sensor once every 5 seconds
void Weather::poll() {
  #if WEATHER != OFF
    if (success && !xBusy) {
      static int phase = 0;
      #if WEATHER == SHT4X || WEATHER == SHT4X_0x45
      // a measurement was started at least 2s ago, read it and start the next one (8.3ms, well before the next read)
      if (++phase < 3) return;
      phase = 0;
      {
        float t, h;
        if (shtRead(&t, &h)) {
          temperature = (t < -60.0F || t > 60.0F) ? NAN : t;
          humidity = h;
        } else { temperature = NAN; humidity = NAN; }
        shtCommand(SHT_CMD_MEASURE_HIGH);
      }
      if (isnan(temperature) || isnan(humidity)) { temperature = NAN; humidity = NAN; }
      #else
      switch (++phase) {
        case 1:
          temperature = bmx.readTemperature();
          if (!isnan(temperature) && (temperature < -60.0F || temperature > 60.0F)) temperature = NAN;
          return;
        break;
        case 2:
          pressure = bmx.readPressure()/100.0F;
          if (!isnan(pressure) && (pressure < 100.0F || pressure > 1100.0F)) pressure = NAN;
          return;
        break;
        case 3: 
          #if WEATHER == BME280 || WEATHER == BME280_0x76 || WEATHER == BME280_SPI
            humidity = bmx.readHumidity();
            if (!isnan(humidity) && (humidity < 0.0F || humidity > 100.0F)) humidity = NAN;
          #endif
          phase = 0;
        break;
      }
      bmx.takeForcedMeasurement();

      // if any measurements are anomalous assume all are invalid
      #if WEATHER == BME280 || WEATHER == BME280_0x76 || WEATHER == BME280_SPI
        if (isnan(temperature) || isnan(pressure) || isnan(humidity)) {
          temperature = NAN;
          pressure = NAN;
          humidity = NAN;
        }
      #else
        if (isnan(temperature) || isnan(pressure)) {
          temperature = NAN;
          pressure = NAN;
        }
      #endif
      #endif // SHT4X

      // apply a 10 sample rolling average to the ambient temperature
      static uint8_t nanCount = 0;
      static bool firstSample = true;
      if (firstSample) {
        firstSample = false;
        averageTemperature = temperature;
      }

      if (!isnan(temperature)) {
        nanCount = 0;
        averageTemperature = (averageTemperature*9.0F + temperature)/10.0F;
      } else {
        if (nanCount < 15) {
          nanCount++;
          DLF("WRN: Weather.poll(), ambient temp. invalid");
        } else {
          averageTemperature = NAN;
          firstSample = true;
          DLF("WRN: Weather.poll(), ambient temp. reset");
        }
      }
    }
    #if WEATHER_SUPRESS_ERRORS == OFF
      else { temperature = NAN; pressure = NAN; humidity = NAN; }
    #endif
  #endif
}

// get temperature in deg. C
float Weather::getTemperature() {
  return averageTemperature;
}

// set temperature in deg. C
bool Weather::setTemperature(float t) {
  if (weatherSensor == WS_NONE) { 
    if (t >= -60.0F && t <= 60.0F) { temperature = t; averageTemperature = t; } else return false;
  }
  return true;
}

// get barometric pressure in hPa/mb
float Weather::getPressure() {
  return pressure;
}

// set barometric pressure in hPa/mb
bool Weather::setPressure(float p) {
  if (weatherSensor == WS_NONE || weatherSensor == WS_SHT4X) { 
    if (p >= 100.0F && p <= 1100.0F) pressure = p; else return false;
  }
  return true;
}

// get relative humidity in %
float Weather::getHumidity() {
  return humidity;
}

// set relative humidity in %
bool Weather::setHumidity(float h) {
  if (weatherSensor == WS_NONE || weatherSensor == WS_BMP280) { 
    if (h >= 0.0F && h <= 100.0F) humidity = h; else return false;
  }
  return true;
}

// get dew point in deg. C
// accurate to +/- 1 deg. C for RH above 50%
float Weather::getDewPoint() {
  return averageTemperature - ((100.0F - humidity)/5.0F);
  // a more accurate formula?
  // return 243.04*(log(humidity/100.0) + ((17.625*averageTemperature)/(243.04 + averageTemperature)))/(17.625 - log(humidity/100.0) - ((17.625*averageTemperature)/(243.04 + averageTemperature)));
}

Weather weather;
