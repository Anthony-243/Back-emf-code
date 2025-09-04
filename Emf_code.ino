
// ESP32 Back EMF Detector
const int emfPin = 35;   // ADC pin connected to voltage divider
const int threshold = 300;  // Adjust threshold after calibration

// For smoothing
const int sampleCount = 10;
int readEMF();

void setup() {
  Serial.begin(115200);
  delay(1000); // Allow time for Serial monitor to open
  Serial.println("Back EMF Detector Initialized...");
}

void loop() {
  int emfValue = readEMF(); // Get averaged EMF reading

  if (emfValue > threshold) {
    Serial.print("Back EMF detected! Value: ");
    Serial.println(emfValue);
  }

  delay(50); // Sampling interval (~20 Hz)
}

// Function to average multiple readings to reduce noise
int readEMF() {
  long sum = 0;
  for (int i = 0; i < sampleCount; i++) {
    sum += analogRead(emfPin);
    delayMicroseconds(200); // Short delay between samples
  }
  return sum / sampleCount;
}