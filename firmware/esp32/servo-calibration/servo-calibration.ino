#include <ESP32Servo.h>

Servo joint1;

const int SERVO_PIN = 18;

void setup() {
    Serial.begin(115200);

    joint1.setPeriodHertz(50);
    joint1.attach(SERVO_PIN, 800, 2200);
    joint1.write(90);

    Serial.println("Enter target angle (0-180):");
}

void loop() {
    if (Serial.available()) {
        String input = Serial.readStringUntil('\n');
        input.trim();

        if (input.length() == 0) return;

        char* end;
        long angle = strtol(input.c_str(), &end, 10);

        if (*end == '\0' && angle >= 0 && angle <= 180) {
            joint1.write(angle);

            Serial.print("Target angle: ");
            Serial.println(angle);
        } else {
            Serial.println("Invalid angle");
        }
    }
}