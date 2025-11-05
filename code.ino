/*
  ESP8266 JSON Publisher + LED control (fixed: use GPIO number)
  - Publishes simulated weather JSON to: weather/station/1
  - Subscribes to control topic: weather/station/1/cmd
  Wiring:
   - LED anode (+) -> 220Ω resistor -> D2 (NodeMCU) which is GPIO4
   - LED cathode (-) -> GND
*/

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

// ======== CONFIG ========
const char* WIFI_SSID = "wael";
const char* WIFI_PASS = "wwwwwwww";
const char* BROKER_IP  = "10.158.14.156"; // your MQTT broker (PC) IP
const uint16_t BROKER_PORT = 1883;

const char* MQTT_PUB_TOPIC = "weather/station/1";
const char* MQTT_SUB_TOPIC = "weather/station/1/cmd";

const unsigned long PUBLISH_INTERVAL_MS = 2000; // 2s
const int LED_PIN = 4; // GPIO4  (NodeMCU D2)
// =======================

WiFiClient espClient;
PubSubClient mqtt(espClient);
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 0, 60000);

unsigned long lastPublish = 0;

// ---------- Helpers ----------
float randFloat(float base, float range) {
  return base + (random(-1000, 1000) / 1000.0) * range;
}

void setLed(bool on) {
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  Serial.print("LED set to ");
  Serial.println(on ? "ON" : "OFF");
}

// handle either plain "ON"/"OFF" or JSON {"cmd":"ON"}
void handleCommand(const String &payload) {
  String p = payload;
  p.trim();
  Serial.print("Command received: ");
  Serial.println(p);

  // try parse as JSON
  if (p.length() > 0 && p[0] == '{') {
    StaticJsonDocument<128> doc;
    DeserializationError err = deserializeJson(doc, p);
    if (!err) {
      const char* cmd = doc["cmd"];
      if (cmd) {
        if (String(cmd) == "ON") { setLed(true); return; }
        if (String(cmd) == "OFF") { setLed(false); return; }
      }
    } // else fallthrough to string handling
  }

  // plain string handling
  if (p.equalsIgnoreCase("ON")) setLed(true);
  else if (p.equalsIgnoreCase("OFF")) setLed(false);
  else Serial.println("Unknown command payload");
}

// MQTT callback
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  handleCommand(msg);
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - start > 20000) {
      Serial.println();
      Serial.println("Retrying WiFi...");
      start = millis();
    }
  }
  Serial.println();
  Serial.print("WiFi IP: ");
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  mqtt.setServer(BROKER_IP, BROKER_PORT);
  mqtt.setCallback(mqttCallback);

  String clientId = "esp8266-" + String(ESP.getChipId(), HEX);
  Serial.print("Connecting to MQTT ");
  Serial.print(BROKER_IP);
  Serial.print(":");
  Serial.println(BROKER_PORT);

  while (!mqtt.connected()) {
    if (mqtt.connect(clientId.c_str())) {
      Serial.println("MQTT connected");
      // subscribe to control topic
      if (mqtt.subscribe(MQTT_SUB_TOPIC)) {
        Serial.print("Subscribed to ");
        Serial.println(MQTT_SUB_TOPIC);
      } else {
        Serial.println("Failed to subscribe to control topic");
      }
    } else {
      Serial.print("MQTT connect failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" -> retry in 2s");
      delay(2000);
    }
  }
}

void publishReading() {
  // timestamp (using NTP client)
  timeClient.update();
  time_t epoch = timeClient.getEpochTime();
  char iso[25];
  struct tm *tmstruct = gmtime(&epoch);
  strftime(iso, sizeof(iso), "%Y-%m-%dT%H:%M:%SZ", tmstruct);

  StaticJsonDocument<200> doc;
  doc["device_id"] = String("esp8266-") + String(ESP.getChipId(), HEX);
  doc["timestamp"] = iso;
  doc["temperature"] = round(randFloat(20.0, 4.0) * 100) / 100.0;
  doc["humidity"]    = round(randFloat(50.0, 10.0) * 100) / 100.0;
  doc["pressure"]    = round(randFloat(1013.0, 3.0) * 100) / 100.0;

  char buffer[256];
  serializeJson(doc, buffer);
  bool ok = mqtt.publish(MQTT_PUB_TOPIC, buffer); // QoS0
  if (ok) {
    Serial.print("Published: ");
    Serial.println(buffer);
  } else {
    Serial.println("Publish failed");
  }
}

void setup() {
  Serial.begin(115200);
  delay(10);
  randomSeed(analogRead(A0));

  pinMode(LED_PIN, OUTPUT);
  setLed(false);

  connectWiFi();
  timeClient.begin();
  connectMQTT();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastPublish >= PUBLISH_INTERVAL_MS) {
    publishReading();
    lastPublish = now;
  }
}
