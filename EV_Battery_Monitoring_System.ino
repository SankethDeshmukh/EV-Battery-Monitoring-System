#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_INA219.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ---------------- WIFI ----------------
const char* ssid = "ev_bms_dashboard";
const char* password = "12345678";

// ---------------- PINS ----------------
#define VOLTAGE_PIN 34
#define BUZZER_PIN 25
#define RED_LED 26
#define GREEN_LED 27
#define MOSFET_SIG_PIN 18
#define TEMP_PIN 4            // DS18B20 data pin (D4 = GPIO4)

// ---------------- BATTERY ----------------
#define LOW_BATTERY_VOLTAGE 6.4
#define HIGH_BATTERY_VOLTAGE 8.4
#define HIGH_TEMP_C 45.0      // over-temperature alert limit

// Standard 0-25V divider module ratio.
// VERIFY against your actual module with a multimeter before battery testing.
float VOLTAGE_SCALE = 5.0;

// ---------------- OBJECTS ----------------
WebServer server(80);
Adafruit_INA219 ina219;
LiquidCrystal_I2C lcd(0x27, 16, 2);   // change to 0x3F if LCD stays blank
OneWire oneWire(TEMP_PIN);
DallasTemperature tempSensor(&oneWire);

// ---------------- VARIABLES ----------------
float temperatureC = 0;
bool tempAvailable = false;
float batteryVoltage = 0;
float current_mA = 0;
float power_mW = 0;
float inaBusVoltage = 0;

bool inaAvailable = false;
bool sensorAlert = false;

// ---------------- I2C SCAN (debug) ----------------
void scanI2C() {
  Serial.println("Scanning I2C bus...");
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("  Found device at 0x");
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (found == 0) Serial.println("  No I2C devices found");
}

// ---------------- VOLTAGE READING ----------------
float readBatteryVoltage() {
  uint32_t total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogReadMilliVolts(VOLTAGE_PIN);
    delay(2);
  }

  float pinVoltage = (total / 10.0) / 1000.0;

  return pinVoltage * VOLTAGE_SCALE;
}

// ---------------- SENSOR UPDATE ----------------
void updateSensors() {
  batteryVoltage = readBatteryVoltage();

  if (inaAvailable) {
    current_mA = ina219.getCurrent_mA();
    inaBusVoltage = ina219.getBusVoltage_V();
    power_mW = ina219.getPower_mW();
  } else {
    current_mA = 0;
    inaBusVoltage = 0;
    power_mW = 0;
  }

  // Temperature (non-blocking: read last conversion, then start the next)
  float t = tempSensor.getTempCByIndex(0);
  if (t == DEVICE_DISCONNECTED_C) {
    tempAvailable = false;
  } else if (t != 85.0) {          // 85.0 = sensor power-on default, ignore
    temperatureC = t;
    tempAvailable = true;
  }
  tempSensor.requestTemperatures();

  sensorAlert =
    (batteryVoltage < LOW_BATTERY_VOLTAGE ||
     batteryVoltage > HIGH_BATTERY_VOLTAGE ||
     (tempAvailable && temperatureC > HIGH_TEMP_C));

  digitalWrite(RED_LED, sensorAlert ? HIGH : LOW);
  digitalWrite(GREEN_LED, sensorAlert ? LOW : HIGH);
  digitalWrite(BUZZER_PIN, sensorAlert ? HIGH : LOW);

  // SAFETY LOCK: MOSFET output remains OFF.
  digitalWrite(MOSFET_SIG_PIN, LOW);
}

// ---------------- LCD DISPLAY ----------------
void updateLCD() {
  lcd.setCursor(0, 0);
  lcd.print("V:");
  lcd.print(batteryVoltage, 2);
  lcd.print("V ");
  if (tempAvailable) {
    lcd.print("T:");
    lcd.print(temperatureC, 1);
    lcd.print("C ");
  } else {
    lcd.print("T:--     ");
  }

  lcd.setCursor(0, 1);
  lcd.print("I:");
  lcd.print(current_mA / 1000.0, 2);
  lcd.print("A       ");
}

// ---------------- WEB DASHBOARD ----------------
const char dashboard[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>EV BMS Dashboard</title>

<style>
body {
  margin: 0;
  font-family: Arial;
  background: #101827;
  color: white;
  text-align: center;
}

header {
  background: #172b46;
  padding: 20px;
}

h1 { color: #38bdf8; }

.container {
  display: grid;
  grid-template-columns: repeat(auto-fit,minmax(145px,1fr));
  gap: 15px;
  padding: 18px;
  max-width: 850px;
  margin: auto;
}

.card {
  background: #1e293b;
  border-radius: 15px;
  padding: 23px 10px;
}

.label {
  color: #94a3b8;
  font-size: 15px;
}

.value {
  font-size: 27px;
  font-weight: bold;
  color: #38bdf8;
  margin-top: 15px;
}

.status {
  padding: 15px;
  margin: 15px auto;
  max-width: 400px;
  border-radius: 10px;
  background: #334155;
}

.good { color: #4ade80; }
.bad { color: #f87171; }

footer {
  color: #94a3b8;
  padding: 20px;
}
</style>
</head>

<body>

<header>
<h1>EV BATTERY MANAGEMENT SYSTEM</h1>
<p>ESP32 Live Monitoring Dashboard</p>
</header>

<div class="container">

<div class="card">
<div class="label">Battery Voltage</div>
<div class="value" id="voltage">-- V</div>
</div>

<div class="card">
<div class="label">Current</div>
<div class="value" id="current">-- A</div>
</div>

<div class="card">
<div class="label">Power</div>
<div class="value" id="power">-- W</div>
</div>

<div class="card">
<div class="label">INA219 Bus Voltage</div>
<div class="value" id="bus">-- V</div>
</div>

<div class="card">
<div class="label">Temperature</div>
<div class="value" id="temp">-- C</div>
</div>

</div>

<div class="status">
<h3>Battery Status</h3>
<h2 id="status">Connecting...</h2>
</div>

<div class="status">
<h3>Sensor Status</h3>
<p id="sensor">Checking...</p>
</div>

<footer>
ESP32 EV BMS | Live data refreshes every second
</footer>

<script>
async function updateDashboard() {
  try {
    const response = await fetch('/api');
    const d = await response.json();

    document.getElementById('voltage').innerText =
      d.voltage.toFixed(2) + ' V';

    document.getElementById('current').innerText =
      d.current.toFixed(3) + ' A';

    document.getElementById('power').innerText =
      d.power.toFixed(2) + ' W';

    document.getElementById('bus').innerText =
      d.bus.toFixed(2) + ' V';

    document.getElementById('temp').innerText =
      d.tempOk ? d.temp.toFixed(1) + ' \u00B0C' : 'N/A';

    const status = document.getElementById('status');

    if (d.alert) {
      status.innerText = 'VOLTAGE / TEMP OUT OF LIMITS';
      status.className = 'bad';
    } else {
      status.innerText = 'VOLTAGE WITHIN CONFIGURED LIMITS';
      status.className = 'good';
    }

    document.getElementById('sensor').innerText =
      d.ina ? 'INA219 Connected' : 'INA219 Not Detected';

  } catch (error) {
    document.getElementById('status').innerText =
      'Connection Lost';
  }
}

setInterval(updateDashboard, 1000);
updateDashboard();
</script>

</body>
</html>
)rawliteral";

// ---------------- API ----------------
// Returns the latest values measured in loop(); does not re-read sensors.
void handleAPI() {
  String json = "{";

  json += "\"voltage\":" + String(batteryVoltage, 3) + ",";
  json += "\"current\":" + String(current_mA / 1000.0, 4) + ",";
  json += "\"power\":" + String(power_mW / 1000.0, 3) + ",";
  json += "\"bus\":" + String(inaBusVoltage, 3) + ",";
  json += "\"temp\":" + String(temperatureC, 1) + ",";
  json += "\"tempOk\":" + String(tempAvailable ? "true" : "false") + ",";
  json += "\"ina\":" + String(inaAvailable ? "true" : "false") + ",";
  json += "\"alert\":" + String(sensorAlert ? "true" : "false");

  json += "}";

  server.send(200, "application/json", json);
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(MOSFET_SIG_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(MOSFET_SIG_PIN, LOW);

  analogReadResolution(12);
  analogSetPinAttenuation(VOLTAGE_PIN, ADC_11db);

  // I2C
  Wire.begin(21, 22);
  scanI2C();

  // LCD
  lcd.begin();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("EV BMS Starting");
  lcd.setCursor(0, 1);
  lcd.print("Please Wait...");

  // INA219
  inaAvailable = ina219.begin();

  if (inaAvailable) {
    ina219.setCalibration_32V_2A();
    Serial.println("INA219 Connected");
  } else {
    Serial.println("INA219 Not Found");
  }

  // DS18B20 temperature sensor
  tempSensor.begin();
  tempSensor.setWaitForConversion(false);   // non-blocking reads
  tempSensor.requestTemperatures();
  Serial.print("DS18B20 sensors found: ");
  Serial.println(tempSensor.getDeviceCount());
  delay(800);                               // let first conversion finish

  // WiFi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("EV BMS Dashboard Started");
  Serial.print("WiFi IP: ");
  Serial.println(WiFi.softAPIP());

  // Web Server
  server.on("/", []() {
    server.send_P(200, "text/html", dashboard);
  });

  server.on("/api", handleAPI);

  server.begin();

  // First reading so the dashboard has data immediately
  updateSensors();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EV BMS READY");
  lcd.setCursor(0, 1);
  lcd.print("WiFi AP Started");
}

// ---------------- MAIN LOOP ----------------
void loop() {
  server.handleClient();

  static unsigned long previousMillis = 0;

  if (millis() - previousMillis >= 1000) {
    previousMillis = millis();

    updateSensors();
    updateLCD();

    Serial.print("Battery: ");
    Serial.print(batteryVoltage);
    Serial.print(" V | Current: ");
    Serial.print(current_mA);
    Serial.print(" mA | Power: ");
    Serial.print(power_mW);
    Serial.print(" mW | Temp: ");
    if (tempAvailable) {
      Serial.print(temperatureC);
      Serial.println(" C");
    } else {
      Serial.println("sensor not found");
    }
  }
}