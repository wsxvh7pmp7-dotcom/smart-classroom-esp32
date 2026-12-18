// Smart Classroom - Noise monitor with MAX4466 microphone, LEDs and buzzer
// Board: ESP32 (ESP32-WROOM-32). Serial Monitor: 115200 baud.

const int SOUND_SENSOR = 34;   // MAX4466 OUT (ADC1)

const int RED_LED = 25;
const int GREEN_LED = 26;

const int BUZZER = 23;

// Noise thresholds (ADC units)
int quietLimit = 150;
int mediumLimit = 250;

// Timing for LED blinking and buzzer signal
unsigned long previousMillis = 0;

int blinkInterval = 1000;
int soundInterval = 1000;

bool ledState = false;
bool buzzerState = false;

void setup() {
  Serial.begin(115200);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  // Read the noise level
  int soundValue = analogRead(SOUND_SENSOR);

  Serial.print("Noise level: ");
  Serial.println(soundValue);

  // 1. QUIET
  if (soundValue < quietLimit) {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
  }
  // 2. NOISY
  else {
    digitalWrite(GREEN_LED, LOW);

    // The louder the noise, the faster the red LED blinks
    if (soundValue < mediumLimit) {
      blinkInterval = 200;
      soundInterval = 200;
    }

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= blinkInterval) {
      previousMillis = currentMillis;

      ledState = !ledState;
      buzzerState = !buzzerState;

      digitalWrite(RED_LED, ledState);
      digitalWrite(BUZZER, buzzerState);
    }
  }

  delay(20);
}
