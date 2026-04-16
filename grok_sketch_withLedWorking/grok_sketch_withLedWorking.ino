#define SOIL_PIN A0
#define SOIL_POWER_PIN 7

HardwareSerial t114Serial(1);

const int RED_PIN   = A4;
const int GREEN_PIN = A5;
const int BLUE_PIN  = A6;

void setup() {
  Serial.begin(115200);
  t114Serial.begin(115200, SERIAL_8N1, 2, 3);

  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  pinMode(SOIL_PIN, INPUT);

  pinMode(SOIL_POWER_PIN, OUTPUT);
  digitalWrite(SOIL_POWER_PIN, LOW);

  Serial.println("Nano ESP32 Soil Sensor + RGB LED Ready");
  Serial.println("Sending to T114 every 10s");
}

int readSoil() {
  digitalWrite(SOIL_POWER_PIN, HIGH);
  delay(100);

  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(SOIL_PIN);
    delay(10);
  }

  digitalWrite(SOIL_POWER_PIN, LOW);
  return sum / 10;
}

void setRGB(int r, int g, int b) {
  analogWrite(RED_PIN, r);
  analogWrite(GREEN_PIN, g);
  analogWrite(BLUE_PIN, b);
}

void loop() {
  int raw = readSoil();

  const int dryValue = 2700;
  const int wetValue = 1250;

  int moisture = map(raw, dryValue, wetValue, 0, 100);
  moisture = constrain(moisture, 0, 100);

  Serial.printf("Raw: %d | Moisture: %d%%\n", raw, moisture);

  if (moisture <=30 ) {
    setRGB(255, 0, 0);
    Serial.println("Status: DRY (Red)");
  }
  else if (moisture > 30 && moisture <= 60) {
    setRGB(0, 0, 255);
    Serial.println("Status: MEDIUM (Yellow)");
  }
  else {
    setRGB(0, 255, 0);
    Serial.println("Status: WET (Green)");
  }

  String msg = "{\"soil\":" + String(moisture) + ",\"raw\":" + String(raw) + "}\n";
  t114Serial.print(msg);

  Serial.print("Sent to T114: ");
  Serial.print(msg);

  delay(3000);
}