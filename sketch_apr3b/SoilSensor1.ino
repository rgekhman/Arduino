#define SOIL_PIN A0

int readSoil() {
  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_PIN);
    delay(10);
  }
  return sum / 10;
}

void setup() {
  Serial.begin(115200);   // USB serial only
  pinMode(SOIL_PIN, INPUT);
}

void loop() {
  int raw = readSoil();

  // Adjust calibration as needed
  int moisture = map(raw, 3550, 3850, 0, 100);
  moisture = constrain(moisture, 0, 100);

  String msg = "{\"soil\":" + String(moisture) + ",\"raw\":" + String(raw) + "}";

  Serial.println(msg);   // output to USB serial

  delay(3000); // every 60 sec
}