#include <WiFi.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ---- ThingSpeak Config ----
const char* ssid = "Wokwi-GUEST"; 
const char* password = "";
String serverName = "http://api.thingspeak.com/update";
String apiKey = "HPRBE9EQWX1WSUKC";   

// ---- DS18B20 Config ----
#define ONE_WIRE_BUS 4
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// ---- Pulse Sensor Simulation ----
#define PULSE_PIN 34   
int pulseValue = 0;

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  sensors.begin();
}

void loop() {
  // Read Temperature
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  // Read Pulse 
  pulseValue = analogRead(PULSE_PIN);
  int bpm = map(pulseValue, 0, 4095, 60, 120); 
  Serial.print("Temp: ");
  Serial.print(tempC);
  Serial.print(" °C  |  BPM: ");
  Serial.println(bpm);

  // Send to ThingSpeak
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = serverName + "?api_key=" + apiKey +
                 "&field1=" + String(tempC) +
                 "&field2=" + String(bpm);
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.println("Data sent to ThingSpeak");
    } else {
      Serial.println("Error sending data");
    }
    http.end();
  }
  delay(20000);
}