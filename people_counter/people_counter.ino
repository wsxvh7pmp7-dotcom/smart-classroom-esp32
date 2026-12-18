// Smart Classroom - People counter with two laser beams and a 16x2 I2C LCD
// Board: ESP32 (ESP32-WROOM-32). Libraries: Wire, LiquidCrystal_I2C.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int S1 = 16;        // laser receiver 1 (outer beam)
const int S2 = 17;        // laser receiver 2 (inner beam)
const int SDA_PIN = 18;   // I2C data
const int SCL_PIN = 19;   // I2C clock

LiquidCrystal_I2C lcd(0x27, 16, 2);

int people = 0;
int lastShown = -1;
int stepState = 0;        // 0 = idle, 1 = saw S1, 2 = saw S2
unsigned long t0 = 0;

void showCount() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("People in room:");
  lcd.setCursor(0, 1);
  lcd.print(people);
  lastShown = people;
}

void setup() {
  pinMode(S1, INPUT_PULLUP);
  pinMode(S2, INPUT_PULLUP);

  Wire.begin(SDA_PIN, SCL_PIN);
  lcd.init();
  lcd.backlight();
  showCount();
}

void loop() {
  bool b1 = (digitalRead(S1) == LOW);   // true = beam 1 interrupted
  bool b2 = (digitalRead(S2) == LOW);   // true = beam 2 interrupted

  if (stepState == 0) {
    if (b1 && !b2) { stepState = 1; t0 = millis(); }       // entering
    else if (b2 && !b1) { stepState = 2; t0 = millis(); }  // leaving
  } else if (stepState == 1 && b2) {
    people++;                     // S1 then S2 = entry
    stepState = 0;
    delay(250);
  } else if (stepState == 2 && b1) {
    if (people > 0) people--;     // S2 then S1 = exit
    stepState = 0;
    delay(250);
  }

  // cancel an incomplete pass after 2 seconds
  if (stepState != 0 && millis() - t0 > 2000) {
    stepState = 0;
  }

  if (people != lastShown) {
    showCount();
  }
}
