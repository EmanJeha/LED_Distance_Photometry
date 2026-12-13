/* MIS Grade 11 - Project 06 - LED Distance Photometry (Arduino IDE version)
   Same messages as the program the website installs, so the website works with either.
   BH1750 (GY-302): VCC -> 5V, GND -> GND, SDA -> A4, SCL -> A5, ADDR -> GND (address 0x23)
   LED: D9 -> 1 kohm resistor -> LED long leg (+), short leg (-) -> GND
   Serial 115200. Sends  B,<ms>,<raw>  every 180 ms  (lux = raw / 1.2).  Commands: L1 / L0 (LED), ?, T (test blink) */
#include <Wire.h>
const uint8_t LED_PIN = 9, BH = 0x23;
bool sensorOK = false;
unsigned long nextRead = 0;
String line;

bool bhCmd(uint8_t c) { Wire.beginTransmission(BH); Wire.write(c); return Wire.endTransmission() == 0; }
bool sensorInit() { return bhCmd(0x01) && bhCmd(0x10); }          // power on, continuous high-resolution mode
bool bhRead(uint16_t &raw) {
  if (Wire.requestFrom(BH, (uint8_t)2) != 2) return false;
  raw = (uint16_t)Wire.read() << 8; raw |= Wire.read(); return true;
}
void command(const String &c) {
  if (c.startsWith("L")) { bool on = c.charAt(1) == '1'; digitalWrite(LED_PIN, on); Serial.println(on ? "# LED on" : "# LED off"); }
  else if (c.startsWith("T")) { for (int k = 0; k < 3; k++) { digitalWrite(LED_PIN, HIGH); delay(150); digitalWrite(LED_PIN, LOW); delay(150); } Serial.println("# TEST done"); }
  else if (c.startsWith("?")) { Serial.println("# MIS LED photometry v1 ready"); if (!sensorOK) Serial.println("# NOSENSOR"); }
}
void setup() {
  pinMode(LED_PIN, OUTPUT); Serial.begin(115200); Wire.begin(); Wire.setClock(100000);
#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(25000, true);                                // a missing sensor never freezes the program
#endif
  for (int k = 0; k < 2; k++) { digitalWrite(LED_PIN, HIGH); delay(120); digitalWrite(LED_PIN, LOW); delay(120); }
  Serial.println("# MIS LED photometry v1 ready");
  sensorOK = sensorInit(); if (!sensorOK) Serial.println("# NOSENSOR");
  nextRead = millis() + 200;
}
void loop() {
  while (Serial.available()) { char c = Serial.read(); if (c == '\n' || c == '\r') { if (line.length()) { command(line); line = ""; } } else if (line.length() < 23) line += c; }
  if ((long)(millis() - nextRead) >= 0) {
    if (!sensorOK) { sensorOK = sensorInit(); Serial.println(sensorOK ? "# SENSOR found" : "# NOSENSOR"); nextRead = millis() + 1000; }
    else { uint16_t raw; if (bhRead(raw)) { Serial.print("B,"); Serial.print(millis()); Serial.print(','); Serial.println(raw); nextRead = millis() + 180; }
           else { sensorOK = false; Serial.println("# NOSENSOR"); nextRead = millis() + 1000; } }
  }
}
