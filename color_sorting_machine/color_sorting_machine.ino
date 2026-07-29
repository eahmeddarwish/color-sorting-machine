/*
 * Color Sorting Machine
 * =====================
 * A small mechatronics rig that reads an object's colour with a TCS3200 colour
 * sensor and routes it to the right bin with two servos: one arm brings the
 * object under the sensor, the other flicks it toward the matching bin.
 *
 * Colours are matched against a small, editable calibration table — add or
 * retune a row to teach it a new colour.
 *
 * Dependency: the built-in "Servo" library.
 * Hardware: Arduino Uno, TCS3200 colour sensor, 2 hobby servos.
 *
 * Note: the sensor's VCC/GND are driven from spare analog pins for breadboard
 * convenience; for a clean build, wire them to the real 5V/GND rails.
 *
 * Author : Ahmed Darwish  <eahmeddarwish@gmail.com>
 * License: MIT
 */

#include <Servo.h>

// ---- TCS3200 pins -------------------------------------------------------- //
#define S0 4
#define S1 5
#define S2 6
#define S3 7
#define SENSOR_OUT 8
#define SENSOR_GND A0     // breadboard convenience — prefer real GND
#define SENSOR_VCC A1     // breadboard convenience — prefer real 5V

// ---- Servos -------------------------------------------------------------- //
#define ARM_SERVO_PIN  11   // brings the object under the sensor
#define SORT_SERVO_PIN 10   // flicks it toward the correct bin
const int ARM_PICK = 63, ARM_READ = 34, ARM_DROP = 8;

Servo armServo, sortServo;

// ---- Colour calibration table ------------------------------------------- //
// Each row: name, sort-servo angle, and inclusive R/G/B frequency windows.
// Read your own values from the Serial monitor and edit these to calibrate.
struct ColorEntry {
  const char* name;
  int  sortAngle;
  int  rMin, rMax, gMin, gMax, bMin, bMax;
};

const ColorEntry COLORS[] = {
  { "Pink",  40, 100, 115, 145, 165, 30, 40 },
  { "Red",   61, 105, 120, 160, 190, 40, 50 },
  { "Blue",  61, 150, 170, 160, 180, 40, 50 },
  { "Green", 50, 140, 155, 130, 155, 37, 50 },
};
const int NUM_COLORS = sizeof(COLORS) / sizeof(COLORS[0]);
const int SORT_UNKNOWN = 120;

void setup() {
  Serial.begin(9600);
  pinMode(S0, OUTPUT); pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT); pinMode(S3, OUTPUT);
  pinMode(SENSOR_OUT, INPUT);
  pinMode(SENSOR_GND, OUTPUT); digitalWrite(SENSOR_GND, LOW);
  pinMode(SENSOR_VCC, OUTPUT); digitalWrite(SENSOR_VCC, HIGH);

  // 20% frequency scaling (S0=HIGH, S1=LOW)
  digitalWrite(S0, HIGH); digitalWrite(S1, LOW);

  armServo.attach(ARM_SERVO_PIN);
  sortServo.attach(SORT_SERVO_PIN);
  armServo.write(ARM_PICK);
  sortServo.write(30);
  delay(1000);
}

void loop() {
  sweepArm(ARM_PICK, ARM_READ);      // move object under the sensor
  delay(1500);

  int r = readColor(LOW,  LOW);      // red-filtered photodiodes
  int g = readColor(HIGH, HIGH);     // green-filtered
  int b = readColor(LOW,  HIGH);     // blue-filtered
  Serial.print("R="); Serial.print(r);
  Serial.print(" G="); Serial.print(g);
  Serial.print(" B="); Serial.println(b);

  int sortAngle = classify(r, g, b);
  sortServo.write(sortAngle);
  delay(800);

  sweepArm(ARM_READ, ARM_DROP);      // drop toward the bin
  delay(1500);
  sweepArm(ARM_DROP, ARM_PICK);      // return for the next object
  sortServo.write(30);
}

// Set the S2/S3 filter, then read the sensor's output frequency (lower = more).
int readColor(int s2, int s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(100);
  return pulseIn(SENSOR_OUT, LOW);
}

// Return the sort-servo angle for the first matching colour, else "unknown".
int classify(int r, int g, int b) {
  for (int i = 0; i < NUM_COLORS; i++) {
    const ColorEntry& c = COLORS[i];
    if (r >= c.rMin && r <= c.rMax &&
        g >= c.gMin && g <= c.gMax &&
        b >= c.bMin && b <= c.bMax) {
      Serial.println(c.name);
      return c.sortAngle;
    }
  }
  Serial.println("Not recognized");
  return SORT_UNKNOWN;
}

// Move the arm smoothly between two angles.
void sweepArm(int from, int to) {
  int step = (from < to) ? 1 : -1;
  for (int pos = from; pos != to; pos += step) {
    armServo.write(pos);
    delay(50);
  }
  armServo.write(to);
}
