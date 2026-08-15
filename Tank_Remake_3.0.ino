#include <IRremote.h>
#include "Arduino.h"
#include "DFRobotDFPlayerMini.h"
#include <SoftwareSerial.h>

// IR Receiver configuration
const int RemotePin = 8;
IRrecv irrecv(RemotePin);
decode_results results;

// Audio player (DFPlayer Mini) configuration
SoftwareSerial softSerial(11, 12);
DFRobotDFPlayerMini myDFPlayer;

// Chassis motor pins
int in1 = 3;
int in2 = 5;
int in3 = 6;
int in4 = 9;

// Turret motor pins
int in1T = 4;
int in2T = 7;
int inE = 10;

// LED pins
int ledL = A0;     // Left indicator
int ledR = A1;     // Right indicator
int ledS = A2;     // Stop light
int ledB = A3;     // Reverse light
int ledLight = A4; // Main headlights

// Timers and blinking configuration
unsigned long prevLED_L = 0;
unsigned long prevLED_R = 0;
unsigned long prevLED_S = 0;

const long timeL = 1000;
const long timeR = 1000;
const long timeS = 1500;
const long blinkInterval = 500;

// LED state flags
bool ledLState = LOW;
bool ledRState = LOW;
bool ledSState = LOW;
bool ledLightState = LOW;
bool ledLeftState = LOW;
bool ledRightState = LOW;
bool blinkingL = false;
bool blinkingR = false;

// Sound state system
enum Sound { NONE, IDLING, MOVING, TURRET, SHOOTING };
Sound currentSound = NONE;
Sound previousSound = NONE;
bool idlingSoundPlaying = true; // Tracks if idle engine sound is playing

void setup() {
  Serial.begin(9600);
  softSerial.begin(9600);

  // Initialize DFPlayer Mini
  if (!myDFPlayer.begin(softSerial, true, true)) {
    while (true) {
      delay(0);  // Halt execution if initialization fails
    }
  }

  // Enable IR receiver
  irrecv.enableIRIn();

  // Configure chassis motor pins
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Configure turret motor pins
  pinMode(in1T, OUTPUT);
  pinMode(in2T, OUTPUT);

  // Configure LED pins
  pinMode(ledL, OUTPUT);
  pinMode(ledR, OUTPUT);
  pinMode(ledS, OUTPUT);
  pinMode(ledB, OUTPUT);
  pinMode(ledLight, OUTPUT);

  // Play initial idle sound
  IdlingSound();
}

void loop() {
  // Process IR remote commands
  if (irrecv.decode(&results)) {
    if (idlingSoundPlaying) {
      myDFPlayer.stop();
      idlingSoundPlaying = false;
    }

    if (results.value == 0xFF18E7) { // UP Button: Move forward
      Forward();
      MovingSound();
      LED_Off_B();
      LED_Off_S();
      LED_Off_L();
      LED_Off_R();
      blinkingL = false;
      blinkingR = false;
    } else if (results.value == 0xFF4AB5) { // Down Button: Move backward
      Backward();
      MovingSound();
      LED_Backward();
      LED_Off_S();
      LED_Off_L();
      LED_Off_R();
      blinkingL = false;
      blinkingR = false;
    } else if (results.value == 0xFF5AA5) { // Left Button: Turn left
      Left();
      MovingSound();
      LED_Off_B();
      LED_Off_S();
      LED_Off_L();
      LED_Off_R();
    } else if (results.value == 0xFF10EF) { // Right Button: Turn right
      Right();
      MovingSound();
      LED_Off_B();
      LED_Off_S();
      LED_Off_L();
      LED_Off_R();
    } else if (results.value == 0xFF38C7) { // Stop Button: Stop movement
      Stop();
      IdlingSound();
      LED_Stop();
      LED_Off_B();
      LED_Off_L();
      LED_Off_R();
      blinkingL = false;
      blinkingR = false;
    } else if (results.value == 0xFF9867) { // Toggle main headlights
      LED_Light();
      LED_Off_B();
      LED_Off_S();
    } else if (results.value == 0xFF6897) { // Toggle left indicator
      LED_Off_B();
      LED_Off_S();
      LED_Left();
      blinkingL = true;
      blinkingR = false;
      prevLED_L = millis();
    } else if (results.value == 0xFFB04F) { // Toggle right indicator
      LED_Off_B();
      LED_Off_S();
      LED_Right();
      blinkingR = true;
      blinkingL = false;
      prevLED_R = millis();
    } else if (results.value == 0xFFA25D) { // Button 1: Rotate turret left
      Left_turret();
      TurretSound();
    } else if (results.value == 0xFFE21D) { // Button 3: Rotate turret right
      Right_turret();
      TurretSound();
    } else if (results.value == 0xFF629D) { // Button 2: Stop turret
      Stop_turret();
      IdlingSound();
    } else if (results.value == 0xFF02FD) { // Button 5: Cannon shot
      ShootSound();
    }
    irrecv.resume();
  }

  // Non-blocking indicator LED blinking
  unsigned long currentMillis = millis();

  if (blinkingL && currentMillis - prevLED_L >= blinkInterval) {
    ledLState = !ledLState;
    digitalWrite(ledL, ledLState);
    prevLED_L = currentMillis;
  }
  if (blinkingR && currentMillis - prevLED_R >= blinkInterval) {
    ledRState = !ledRState;
    digitalWrite(ledR, ledRState);
    prevLED_R = currentMillis;
  }

  // Auto turn off stop lights after delay
  if (ledSState == HIGH && currentMillis - prevLED_S >= timeS) {
    ledSState = LOW;
    digitalWrite(ledS, ledSState);
  }
}

// Chassis Control

void Backward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void Forward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void Left() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void Right() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void Stop() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

// Turret Control

void Stop_turret() {
  digitalWrite(in1T, LOW);
  digitalWrite(in2T, LOW);
}

void Left_turret() {
  digitalWrite(in1T, HIGH);
  digitalWrite(in2T, LOW);
  analogWrite(inE, 165);
}

void Right_turret() {
  digitalWrite(in1T, LOW);
  digitalWrite(in2T, HIGH);
  analogWrite(inE, 165);
}

// Audio Control

void IdlingSound() {
  previousSound = currentSound;
  myDFPlayer.volume(18);
  myDFPlayer.play(1);
  myDFPlayer.loop(1);
  currentSound = IDLING;
}

void MovingSound() {
  previousSound = currentSound;
  myDFPlayer.volume(28);
  myDFPlayer.play(2);
  myDFPlayer.loop(2);
  currentSound = MOVING;
}

void TurretSound() {
  previousSound = currentSound;
  myDFPlayer.volume(25);
  myDFPlayer.play(4);
  myDFPlayer.loop(4);
  currentSound = TURRET;
}

void ShootSound() {
  previousSound = currentSound;
  myDFPlayer.volume(25);
  myDFPlayer.play(3);

  delay(1000); // Wait for shooting sound effect to complete

  // Restore previous background sound
  if (previousSound == IDLING) {
    IdlingSound();
  } else if (previousSound == MOVING) {
    MovingSound();
  } else if (previousSound == TURRET) {
    TurretSound();
  }
}

// LED Control

void LED_Light() {
  if (ledLightState == LOW) {
    digitalWrite(ledLight, HIGH);
    ledLightState = HIGH;
  } else {
    digitalWrite(ledLight, LOW);
    ledLightState = LOW;
  }
}

void LED_Backward() {
  digitalWrite(ledB, HIGH);
}

void LED_Stop() {
  digitalWrite(ledS, HIGH);
  prevLED_S = millis();
  ledSState = HIGH;
}

void LED_Left() {
  if (blinkingL) {
    blinkingL = false;
    digitalWrite(ledL, LOW);
    ledLState = LOW;
  } else {
    blinkingL = true;
    blinkingR = false;
    digitalWrite(ledR, LOW);
    digitalWrite(ledL, HIGH);
    prevLED_L = millis();
  }
}

void LED_Right() {
  if (blinkingR) {
    blinkingR = false;
    digitalWrite(ledR, LOW);
    ledRState = LOW;
  } else {
    blinkingR = true;
    blinkingL = false;
    digitalWrite(ledL, LOW);
    digitalWrite(ledR, HIGH);
    prevLED_R = millis();
  }
}

void LED_Off_L() {
  digitalWrite(ledL, LOW);
}

void LED_Off_R() {
  digitalWrite(ledR, LOW);
}

void LED_Off_B() {
  digitalWrite(ledB, LOW);
}

void LED_Off_S() {
  digitalWrite(ledS, LOW);
}