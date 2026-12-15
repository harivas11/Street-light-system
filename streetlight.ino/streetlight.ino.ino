// SMART STREETLIGHT SYSTEM
// Arduino UNO + LDR + 3 IR Sensors + 3 LEDs

// LED Pins (PWM)
const int led1 = 3;
const int led2 = 5;
const int led3 = 6;

// Sensor Pins
const int ldr = A5;
const int ir1 = A0;
const int ir2 = A1;
const int ir3 = A2;

// Brightness levels
const int DIM_LEVEL = 51;    // 20% brightness
const int FULL_LEVEL = 255;  // 100% brightness

// Detection threshold
const int LDR_THRESHOLD = 500;
const int IR_THRESHOLD = 300;

// LED boost duration
const unsigned long boostTime = 1000;

unsigned long timer1 = 0;
unsigned long timer2 = 0;
unsigned long timer3 = 0;

void setup() {
  Serial.begin(9600);

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  pinMode(ldr, INPUT);

  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(ir3, INPUT);
}

void loop() {

  int lightValue = analogRead(ldr);

  int sensor1 = analogRead(ir1);
  int sensor2 = analogRead(ir2);
  int sensor3 = analogRead(ir3);

  Serial.print("LDR: ");
  Serial.println(lightValue);

  // DAYTIME: Turn OFF all LEDs
  if (lightValue > LDR_THRESHOLD) {

    analogWrite(led1, 0);
    analogWrite(led2, 0);
    analogWrite(led3, 0);

    timer1 = 0;
    timer2 = 0;
    timer3 = 0;
  }

  // NIGHTTIME: Activate smart lighting
  else {

    unsigned long currentTime = millis();

    // IR Sensor 1 controls LED 1
    if (sensor1 < IR_THRESHOLD) {
      timer1 = currentTime;
    }

    // IR Sensor 2 controls LED 2
    if (sensor2 < IR_THRESHOLD) {
      timer2 = currentTime;
    }

    // IR Sensor 3 controls LED 3
    if (sensor3 < IR_THRESHOLD) {
      timer3 = currentTime;
    }

    // LED 1 brightness control
    if (timer1 != 0 &&
        currentTime - timer1 < boostTime) {
      analogWrite(led1, FULL_LEVEL);
    }
    else {
      analogWrite(led1, DIM_LEVEL);
    }

    // LED 2 brightness control
    if (timer2 != 0 &&
        currentTime - timer2 < boostTime) {
      analogWrite(led2, FULL_LEVEL);
    }
    else {
      analogWrite(led2, DIM_LEVEL);
    }

    // LED 3 brightness control
    if (timer3 != 0 &&
        currentTime - timer3 < boostTime) {
      analogWrite(led3, FULL_LEVEL);
    }
    else {
      analogWrite(led3, DIM_LEVEL);
    }
  }

  delay(50);
}