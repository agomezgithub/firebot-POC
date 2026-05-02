#include <Arduino.h>

struct SensorReading {
  float voc;
  float temperature;
  float humidity;
};

String nodeId = "NODE_001";

SensorReading readSimulatedSensors() {
  static float voc = 120.0;
  voc += random(-5, 10);

  SensorReading r;
  r.voc = voc;
  r.temperature = 24.0 + random(-10, 10) / 10.0;
  r.humidity = 45.0 + random(-20, 20) / 10.0;
  return r;
}

bool detectAlert(SensorReading r) {
  return r.voc > 180.0;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("FireBot node simulator started");
}

void loop() {
  SensorReading r = readSimulatedSensors();
  bool alert = detectAlert(r);

  Serial.print("{\"node_id\":\"");
  Serial.print(nodeId);
  Serial.print("\",\"voc\":");
  Serial.print(r.voc);
  Serial.print(",\"temp\":");
  Serial.print(r.temperature);
  Serial.print(",\"humidity\":");
  Serial.print(r.humidity);
  Serial.print(",\"alert\":");
  Serial.print(alert ? "true" : "false");
  Serial.println("}");

  delay(3000);
}