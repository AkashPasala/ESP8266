#include <Servo.h>

#define IR_SENSOR D1
#define RED_LASER D2      // Red LED + Laser together
#define GREEN_LED D3
#define BUZZER D4
#define SERVO_PIN D5

Servo myServo;
unsigned long triggerTime = 0;
bool alarmActive = false;

void setup() {
  Serial.begin(115200);

  pinMode(IR_SENSOR, INPUT);
  pinMode(RED_LASER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(90);  // Neutral position

  Serial.println("System Ready...");
}

void loop() {
  int irValue = digitalRead(IR_SENSOR);

  // If IR sensor detects object once — start 10s alarm timer
  if (irValue == LOW && !alarmActive) {
    alarmActive = true;
    triggerTime = millis(); // Store current time
    Serial.println("Object Detected! Starting 10 seconds alarm...");
  }

  // If alarm period still running (10 seconds)
  if (alarmActive && millis() - triggerTime <= 10000) {

    digitalWrite(RED_LASER, HIGH);   // Red LED + Laser ON
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, LOW);

    // Servo back-and-forth motion
    myServo.write(0);
    delay(300);
    myServo.write(180);
    delay(300);

  } else {
    // Alarm finished — return to normal mode
    alarmActive = false;

    digitalWrite(RED_LASER, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    myServo.write(90); // Stop servo

    Serial.println("No Object. System Idle...");
    delay(200);
  }
}
