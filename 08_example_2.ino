// Arduino pin assignment
#define PIN_LED 9
#define PIN_TRIG 12 // sonar sensor TRIGGER
#define PIN_ECHO 13 // sonar sensor ECHO

// configurable parameters
#define SND_VEL 346.0 // sound velocity at 24 celsius degree (unit: m/sec)
#define INTERVAL 25 // sampling interval (unit: msec)
#define PULSE_DURATION 10 // ultra-sound Pulse Duration (unit: usec)
#define _DIST_MIN 100.0 // minimum distance to be measured (unit: mm)
#define _DIST_MAX 300.0 // maximum distance to be measured (unit: mm)
#define _DIST_PEAK 200.0 // distance for peak brightness (unit: mm)

#define TIMEOUT ((INTERVAL / 2) * 1000.0) // maximum echo waiting time (unit: usec)
#define SCALE (0.001 * 0.5 * SND_VEL) // coefficent to convert duration to distance

unsigned long last_sampling_time; // unit: msec

void setup() {
  // initialize GPIO pins
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT); // sonar TRIGGER
  pinMode(PIN_ECHO, INPUT); // sonar ECHO
  digitalWrite(PIN_TRIG, LOW); // turn-off Sonar

  // initialize serial port
  Serial.begin(57600);
}

void loop() {
  float distance;

  // wait until next sampling time.
  if (millis() < (last_sampling_time + INTERVAL)) {
    return;
  }

  distance = USS_measure(PIN_TRIG, PIN_ECHO); // read distance

  int brightness = 255; // Default to OFF (analogWrite(pin, 255))

  if ((distance > _DIST_MIN) && (distance <= _DIST_PEAK)) {
    // Left side of the triangle: from 100mm (off) to 200mm (max brightness)
    // Map distance (100-200) to analogWrite value (255-0)
    brightness = map(distance, _DIST_MIN, _DIST_PEAK, 255, 0);
  } else if ((distance > _DIST_PEAK) && (distance < _DIST_MAX)) {
    // Right side of the triangle: from 200mm (max brightness) to 300mm (off)
    // Map distance (200-300) to analogWrite value (0-255)
    brightness = map(distance, _DIST_PEAK, _DIST_MAX, 0, 255);
  }

  analogWrite(PIN_LED, brightness);

  // output the distance and brightness to the serial port
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" mm, Brightness: ");
  Serial.println(brightness);

  // update last sampling time
  last_sampling_time = millis();
}

// get a distance reading from USS. return value is in millimeter.
float USS_measure(int TRIG, int ECHO)
{
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(PULSE_DURATION);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, TIMEOUT) * SCALE;
}
