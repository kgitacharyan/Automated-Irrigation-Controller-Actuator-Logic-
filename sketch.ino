// Project 2: Automated Irrigation Controller (ESP32 + Analog Moisture + Relay)

const int SOIL_PIN  = 34;   // ADC1 input pin connected to potentiometer/sensor SIG
const int RELAY_PIN = 26;   // Digital output pin connected to relay IN

// Set to false for standard HIGH-triggered Wokwi relay modules (IN = HIGH -> ON).
// Set to true if your relay is Active-LOW (IN = LOW -> ON).
const bool RELAY_ACTIVE_LOW = false;

// Calibrated raw ADC anchors (12-bit scale: 0 to 4095)
// Dry soil (0% moisture) -> higher ADC, Wet soil (100% moisture) -> lower ADC
const int ADC_DRY = 4095;
const int ADC_WET = 0;

// EMA smoothing factor (0.1 to 0.3) and oversampling count
const float EMA_ALPHA   = 0.25f;
const int   OVERSAMPLES = 16;

// Hysteresis thresholds in moisture percentage (%)
const int MOISTURE_ON_THRESHOLD  = 30;  // Turn pump ON below 30%
const int MOISTURE_OFF_THRESHOLD = 45;  // Turn pump OFF above 45%

float emaRaw      = 0.0f;
bool  emaReady    = false;
bool  pumpRunning = false;

int readOversampledADC(int pin, int samples) {
  long sum = 0;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }
  return (int)(sum / samples);
}

int getRelayPinLevel(bool turnOn) {
  if (RELAY_ACTIVE_LOW) {
    return turnOn ? LOW : HIGH;
  }
  return turnOn ? HIGH : LOW;
}

void applyRelayOutput(bool turnOn) {
  digitalWrite(RELAY_PIN, getRelayPinLevel(turnOn));
}

void setPumpState(bool turnOn) {
  if (turnOn != pumpRunning) {
    pumpRunning = turnOn;
    applyRelayOutput(pumpRunning);
    Serial.println("==========================================");
    Serial.print("PUMP STATE CHANGED -> ");
    Serial.println(pumpRunning ? "ON (ACTIVE)" : "OFF (STANDBY)");
    Serial.println("==========================================");
  } else {
    applyRelayOutput(pumpRunning);
  }
}

void setup() {
  // Safe initialization: force OFF level BEFORE setting pinMode OUTPUT
  // so the pump does not accidentally trigger during MCU boot/reset
  applyRelayOutput(false);
  pinMode(RELAY_PIN, OUTPUT);

  Serial.begin(115200);
  analogReadResolution(12); // ESP32 ADC range: 0 - 4095

  pumpRunning = false;
  applyRelayOutput(false);

  Serial.println("Automated Irrigation Controller Ready!");
  Serial.println("Thresholds -> ON: < 30% | Deadband: 30% - 45% | OFF: > 45%");
}

void loop() {
  int rawSample = readOversampledADC(SOIL_PIN, OVERSAMPLES);

  if (!emaReady) {
    emaRaw   = (float)rawSample;
    emaReady = true;
  } else {
    emaRaw = (EMA_ALPHA * (float)rawSample) + ((1.0f - EMA_ALPHA) * emaRaw);
  }

  int filteredAdc = (int)round(emaRaw);
  int moisturePct = map(filteredAdc, ADC_DRY, ADC_WET, 0, 100);
  moisturePct = constrain(moisturePct, 0, 100);

  // Hysteresis state machine
  if (moisturePct < MOISTURE_ON_THRESHOLD) {
    setPumpState(true);
  } else if (moisturePct > MOISTURE_OFF_THRESHOLD) {
    setPumpState(false);
  }
  // Between 30% and 45% (inclusive), keep current pumpRunning state

  int pinLevel = getRelayPinLevel(pumpRunning);

  Serial.print("Raw ADC: ");
  Serial.print(rawSample);
  Serial.print(" | EMA ADC: ");
  Serial.print(filteredAdc);
  Serial.print(" | Moisture: ");
  Serial.print(moisturePct);
  Serial.print("% | Relay IN: ");
  Serial.print(pinLevel == HIGH ? "HIGH" : "LOW");
  Serial.print(" | Pump: ");
  Serial.println(pumpRunning ? "ON (ACTIVE)" : "OFF (STANDBY)");

  delay(400);
}