#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

#define DHTPIN 15
#define DHTTYPE DHT22

#define LDRPIN 34
#define LEDPIN 2
#define BUTTONPIN 5

DHT dht(DHTPIN, DHTTYPE);

WiFiClient espClient;
PubSubClient client(espClient);

// CONFIGURE AQUI:
const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";

bool mute = false;

void reconnect() {
  while (!client.connected()) {
    client.connect("ESP32-HOME-OFFICE");
    delay(500);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LEDPIN, OUTPUT);
  pinMode(BUTTONPIN, INPUT_PULLUP);

  dht.begin();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(200);

  client.setServer(mqtt_server, 1883);
}

void publishTelemetry(float t, float h, int light, bool alert) {
  StaticJsonDocument<256> doc;

  doc["temperature"] = t;
  doc["humidity"] = h;
  doc["light_level"] = light;
  doc["alert"] = alert;

  char buffer[256];
  serializeJson(doc, buffer);

  client.publish("homeoffice/telemetry", buffer);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int light = analogRead(LDRPIN);

  bool alert = (t > 30 || h < 35 || light < 1500);

  Serial.print("Temperatura: ");
  Serial.println(t);

  Serial.print("Umidade: ");
  Serial.println(h);

  Serial.print("Luminosidade: ");
  Serial.println(light);

  Serial.print("Alerta: ");
  Serial.println(alert ? "SIM" : "NÃO");
  Serial.println("-----");

  if (digitalRead(BUTTONPIN) == LOW) mute = true;

  digitalWrite(LEDPIN, alert ? HIGH : LOW);

  publishTelemetry(t, h, light, alert);

  delay(2000);
}
