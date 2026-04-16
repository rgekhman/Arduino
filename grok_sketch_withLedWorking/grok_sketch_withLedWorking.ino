#define SOIL_PIN A0

// UART to Heltec T114 - TX only
HardwareSerial t114Serial(1);

// RGB LED pins (change if you use different pins)
const int RED_PIN   = 4;
const int GREEN_PIN = 5;
const int BLUE_PIN  = 6;

void setup() {
  Serial.begin(115200);                    // USB debug monitor
  
  // UART to T114: RX=2 (unused), TX=3
  t114Serial.begin(115200, SERIAL_8N1, 2, 3);

  // RGB LED pins as outputs
  pinMode(RED_PIN,   OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN,  OUTPUT);

  pinMode(SOIL_PIN, INPUT);

  Serial.println("Nano ESP32 Soil Sensor + RGB LED Ready");
  Serial.println("Sending to T114 every 10s");
}

int readSoil() {
  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_PIN);
    delay(10);
  }
  return sum / 10;
}

// Set RGB color (0-255 for each channel)
void setRGB(int r, int g, int b) {
  analogWrite(RED_PIN,   r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN,  b);
}

void loop() {
  int raw = readSoil();

  // === Correct mapping for capacitive sensor (higher raw = drier) ===
  // Change these two values after testing your sensor!
  const int dryValue = 2700;   // raw value in very dry soil / air
  const int wetValue = 1250;   // raw value in wet soil / water

  int moisture = map(raw, dryValue, wetValue, 0, 100);
  moisture = constrain(moisture, 0, 100);

  // Show moisture on Serial Monitor
  Serial.printf("Raw: %d | Moisture: %d%%\n", raw, moisture);

  // === Set LED color based on moisture ===
  if (moisture <= 40) {
    setRGB(255, 0, 0);      // Red - Dry
    Serial.println("Status: DRY (Red)");
  }
  else if (moisture > 40 && moisture < 70) {
    setRGB(0, 255, 0);     // Yellow/Orange - Medium
    Serial.println("Status: MEDIUM (Yellow)");
  }
  else {
    setRGB(0, 0, 255);      // Green - Wet
    Serial.println("Status: WET (Green)");
  }

  // === Send clean JSON to T114 for Meshtastic ===
  String msg = "{\"soil\":" + String(moisture) + ",\"raw\":" + String(raw) + "}\n";
  t114Serial.print(msg);

  Serial.print("Sent to T114: ");
  Serial.print(msg);

  delay(10000);   // every 10 seconds
}