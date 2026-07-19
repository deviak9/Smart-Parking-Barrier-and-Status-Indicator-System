#include <ESP32Servo.h>

// Hardware Pin Definitions
const int POT_PIN = 34;
const int RED_PIN = 25;
const int GREEN_PIN = 26;
const int BLUE_PIN = 27;
const int SERVO_PIN = 18;

Servo parkingGate;

// Reusable function to manage RGB colors using PWM signals
void setColor(int red, int green, int blue) {
  analogWrite(RED_PIN, red);
  analogWrite(GREEN_PIN, green);
  analogWrite(BLUE_PIN, blue);
}

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);
  
  // Attach Servo motor to defined GPIO
  parkingGate.attach(SERVO_PIN);
  
  // Configure RGB LED pins as outputs
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void loop() {
  // Read analog value from potentiometer (0 - 4095)
  int potValue = analogRead(POT_PIN);
  
  String parkingStatus = "";
  int gateAngle = 0;

  // Threshold evaluation logic based on assignment parameters
  if (potValue >= 0 && potValue <= 1365) {
    parkingStatus = "Parking Full";
    setColor(255, 0, 0); // Red
    gateAngle = 0;       // Gate Closed
  } 
  else if (potValue >= 1366 && potValue <= 2730) {
    parkingStatus = "Limited Space";
    setColor(255, 255, 0); // Yellow
    gateAngle = 90;        // Half Open
  } 
  else if (potValue >= 2731 && potValue <= 4095) {
    parkingStatus = "Parking Available";
    setColor(0, 255, 0); // Green
    gateAngle = 180;     // Gate Open
  }

  // Actuate Servo
  parkingGate.write(gateAngle);

  // Telemetry output to Serial Monitor
  Serial.print("Pot Value: ");
  Serial.print(potValue);
  Serial.print(" | Status: ");
  Serial.print(parkingStatus);
  Serial.print(" | Gate Angle: ");
  Serial.print(gateAngle);
  Serial.println(" deg");

  delay(200); // Small stability delay
}