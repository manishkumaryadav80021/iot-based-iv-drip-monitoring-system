#include <HX711.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- PINS ----------------
#define DT 32
#define SCK 33
#define IR_PIN 4
#define BUZZER 5

// ---------------- OBJECTS ----------------
HX711 scale;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- VARIABLES ----------------
volatile bool dropSignal = false;
int dropCount = 0;

float dropVolume = 0.05; // ml per drop

float flowRate = 0;
float avgFlow = 0;
float finalFlow = 0;

float alpha = 0.3;

float volumeRemaining = 0;
float initialVolume = 0;
float tRemaining = 0;

float calibration_factor = 762.63;

// -------- Medical Limits --------
float minFlow = 1.0;
float maxFlow = 4.0;

// -------- ML BUFFER --------
#define BUFFER_SIZE 20
float flowBuffer[BUFFER_SIZE];
float timeBuffer[BUFFER_SIZE];

int bufferIndex = 0;
bool bufferFilled = false;
unsigned long timeCounter = 0;

bool systemStarted = false;

// ---------------- INTERRUPT ----------------
void IRAM_ATTR isr() {
  dropSignal = true;
}

// ---------------- BUFFER ----------------
void updateBuffer(float val) {
  flowBuffer[bufferIndex] = val;
  timeBuffer[bufferIndex] = timeCounter++;

  bufferIndex++;
  if (bufferIndex >= BUFFER_SIZE) {
    bufferIndex = 0;
    bufferFilled = true;
  }
}

float getMean() {
  int size = bufferFilled ? BUFFER_SIZE : bufferIndex;
  float sum = 0;
  for (int i = 0; i < size; i++) sum += flowBuffer[i];
  return (size > 0) ? sum / size : 0;
}

// ---------------- LINEAR REGRESSION ----------------
float getLinearRegressionPrediction() {
  int n = bufferFilled ? BUFFER_SIZE : bufferIndex;
  if (n < 2) return avgFlow;
  float sumX = 0, sumY = 0, sumXY = 0, sumXX = 0;
  for (int i = 0; i < n; i++) {
    float x = timeBuffer[i];
    float y = flowBuffer[i];
    sumX += x;
    sumY += y;
    sumXY += x * y;
    sumXX += x * x;
  }
  float denom = (n * sumXX - sumX * sumX);
  if (denom == 0) return avgFlow;
  float slope = (n * sumXY - sumX * sumY) / denom;
  float intercept = (sumY - slope * sumX) / n;
  float nextX = timeCounter;
  float prediction = slope * nextX + intercept;
  return prediction;
}

// ---------------- DROP HANDLER ----------------
void handleDrops() {

  static bool lock = false;
  static unsigned long lastTime = 0;
  const unsigned long debounceTime = 80; // improved

  if (dropSignal) {
    dropSignal = false;

    unsigned long now = millis();

    if (!lock && (now - lastTime > debounceTime)) {
      dropCount++;
      lock = true;
      lastTime = now;
    }
  }

  if (digitalRead(IR_PIN) == HIGH) {
    lock = false;
  }
}

// ---------------- SETUP ----------------
unsigned long lastCalcTime = 0;

void setup() {
  Serial.begin(115200);

  pinMode(IR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(IR_PIN), isr, FALLING);

  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  scale.begin(DT, SCK);

  lcd.setCursor(0, 0);
  lcd.print("Remove Weight");
  delay(3000);

  scale.set_scale();
  scale.tare();

  lcd.clear();
  lcd.print("Ready...");
  delay(2000);

  lastCalcTime = millis();
}

// ---------------- LOOP ----------------
void loop() {

  handleDrops();

  scale.set_scale(calibration_factor);
  float weight = scale.get_units(10);

  if (abs(weight) < 0.5) weight = 0;

  // Start detection
  if (!systemStarted && weight > 20) {
    initialVolume = weight;
    systemStarted = true;

    lcd.clear();
    lcd.print("Init:");
    lcd.print(initialVolume, 0);
    lcd.print("ml");
    delay(2000);
  }

  unsigned long now = millis();
  float dt = (now - lastCalcTime) / 1000.0;
  if (dt >= 1.0) {
    flowRate = (dropCount * dropVolume) / dt * 60;
    // EMA smoothing
    avgFlow = alpha * flowRate + (1 - alpha) * avgFlow;
    dropCount = 0;
    lastCalcTime = now;
    volumeRemaining = weight;
    // -------- ML --------
    updateBuffer(avgFlow);

    float mean = getMean();
    float lrFlow = getLinearRegressionPrediction();

    // FINAL COMBINED FLOW
    finalFlow = (avgFlow + mean + lrFlow) / 3;

    // -------- TIME --------
    if (finalFlow > 0)
      tRemaining = volumeRemaining / finalFlow;
    else
      tRemaining = 0;

    // -------- STATUS --------
    String status;
    digitalWrite(BUZZER, LOW);

    if (!bufferFilled) {
      status = "LEARN";
    }
    else if (volumeRemaining < 10) {
      status = "EMPTY";
      digitalWrite(BUZZER, HIGH);
    }
    else if (finalFlow < minFlow) {
      status = "BLOCK";
      digitalWrite(BUZZER, HIGH);
    }
    else if (finalFlow > maxFlow) {
      status = "FAST";
      digitalWrite(BUZZER, HIGH);
    }
    else {
      status = "NORMAL";
    }

    // -------- LCD --------
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("F:");
    lcd.print(finalFlow, 1);

    lcd.setCursor(9, 0);
    lcd.print("T:");
    lcd.print(tRemaining, 0);

    lcd.setCursor(0, 1);

    if (status == "BLOCK") lcd.print("BLOCKED!");
    else if (status == "FAST") lcd.print("FAST FLOW!");
    else if (status == "EMPTY") lcd.print("EMPTY!");
    else if (status == "LEARN") lcd.print("LEARNING...");
    else lcd.print("NORMAL");

    // -------- SERIAL --------
    Serial.print("Flow: ");
    Serial.print(finalFlow);
    Serial.print(" ml/min | Vol: ");
    Serial.print(volumeRemaining);
    Serial.print(" | Time: ");
    Serial.print(tRemaining);
    Serial.print(" | Status: ");
    Serial.println(status);
  }
}