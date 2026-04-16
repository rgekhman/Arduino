// ====================== Arduino Nano ESP32 Sketch ======================

#define SOIL_PIN A0

// Use UART1 on Nano ESP32 (you can freely choose almost any pins)
HardwareSerial t114Serial(1);   // UART1

void setup() {
  Serial.begin(115200);                    // USB debug monitor (works fine)
  
  // Choose any free pins you want. Good safe choices on Nano ESP32:
  // Example: TX on D3 (GPIO), RX on D2 (not really used)
  t114Serial.begin(115200, SERIAL_8N1, 2, 3);   // RX=2, TX=3   <--- Change if needed

  pinMode(SOIL_PIN, INPUT);
  
  Serial.println("Nano ESP32 Soil Sensor Ready");
  Serial.println("Sending JSON to Heltec T114 every 10 seconds...");
}

int readSoil() {
  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_PIN);
    delay(10);
  }
  return sum / 10;
}

void loop() {
  int raw = readSoil();

 // Example calibration - adjust these two values by testing!
const int dryValue  = 2700;   // sensor in dry soil or air
const int wetValue  = 1250;   // sensor in very wet soil or water

  int moisture = map(raw, dryValue, wetValue, 0, 100);
  moisture = constrain(moisture, 0, 100);

  // Clean short message + newline (very important for Meshtastic SIMPLE mode)
  String msg = "{\"soil\":" + String(moisture) + ",\"raw\":" + String(raw) + "}\n";

  t114Serial.print(msg);          // Send to T114

  Serial.print("Sent: ");
  Serial.print(msg);              // Show on USB Serial Monitor for debugging

  delay(10000);
}