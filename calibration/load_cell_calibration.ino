#include "HX711.h"

#define DT 32
#define SCK 33

HX711 scale;

void setup() {
  Serial.begin(115200);
  scale.begin(DT, SCK);
  Serial.println("Remove all weight...");
  delay(3000);
  scale.set_scale();
  scale.tare();   // ZERO set
  Serial.println("Zero done ✅");
  Serial.println("Now place known weight (e.g. 100g)");
  delay(5000);
}
void loop() {
  long reading = scale.get_units(10); // average reading
  Serial.print("Reading: ");
  Serial.println(reading);
  Serial.println("Enter actual weight in grams (e.g. 100):");
  while (!Serial.available());  // wait input
  float known_weight = Serial.parseFloat();
  float calibration_factor = reading / known_weight;
  Serial.println("=================================");
  Serial.print("Calibration Factor = ");
  Serial.println(calibration_factor);
  Serial.println("=================================");
  delay(10000); // repeat after some time
}