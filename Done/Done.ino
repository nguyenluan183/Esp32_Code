#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define FAN_PIN 8

float ON_TEMP  = 32.0;
float OFF_TEMP = 30.0;

DHT dht(DHTPIN, DHTTYPE);
bool fanOn = false;

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, HIGH); // tắt quạt ban đầu
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) return;

  if (t >= ON_TEMP) {
    fanOn = true;
    digitalWrite(FAN_PIN, fanOn);   // BẬT quạt
  } 
  else if (t <= OFF_TEMP) {
    fanOn = false;
    digitalWrite(FAN_PIN, fanOn);  // TẮT quạt
  }

  Serial.print("T: "); Serial.print(t);
  Serial.print("  FAN: ");
  Serial.println(fanOn ? "ON" : "OFF");

  delay(2000);
}
