
#define SOIL_PIN A0
// #include "RTClib.h"

// RTC_DS3231 rtc;
HardwareSerial mySerial(1);  // UART1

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
  mySerial.begin(115200, SERIAL_8N1, 9, 10);
 // RX = GPIO9, TX = GPIO10 (change if needed) 
  pinMode(SOIL_PIN, INPUT);
}

void loop() {
  int raw = readSoil();

  //DateTime now = rtc.now();

  // Adjust calibration as needed
  int moisture = map(raw, 3550, 3850, 0, 100);
  moisture = constrain(moisture, 0, 100);

  String msg = "{\"soil\":" + String(moisture) + ",\"raw\":" + String(raw) + "}";

  //String msgTime = String(now.hour()) + ":" + String(now.minute());

  
  mySerial.println(msg);
  Serial.println(msg);   // output to USB serial
  delay(10000); // every 60 sec
}