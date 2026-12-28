// Parking sensor: HC-SR04 drives an LED and a buzzer
const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int LED_PIN = 7;
const int BUZZER_PIN = 6;

const unsigned long READ_INTERVAL_MS = 200;
const float WARN_CM = 30.0;
const float DANGER_CM = 10.0;

unsigned long lastRead = 0;

// Returns distance in cm, or -1 if no echo
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2;
}

void respond(float cm) {
  if (cm < 0 || cm > WARN_CM) {       // safe
    digitalWrite(LED_PIN, LOW);
    noTone(BUZZER_PIN);
  } else if (cm > DANGER_CM) {        // warning
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 1000, 80);
  } else {                            // danger
    digitalWrite(LED_PIN, HIGH);
    tone(BUZZER_PIN, 2000);
  }
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();
    float cm = readDistanceCm();
    if (cm < 0) {
      Serial.println("No echo");
    } else {
      Serial.print("Distance: ");
      Serial.print(cm);
      Serial.println(" cm");
    }
    respond(cm);
  }
}
