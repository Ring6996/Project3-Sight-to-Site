//Group member: Lydia Li, Kexuan Zhuang, Teresia Qi
//We get reference from: https://projecthub.arduino.cc/Kub_Luk/using-serial-monitor-to-control-servo-motor-c55083?utm

#include <Servo.h>


Servo myServo;
const int servoPin = 8;           
const int IDLE_ANGLE = 0;         
const int WAVE_ANGLE = 60;        // Swivel angle
const long WAVE_DURATION = 400;   // Duration


char incomingByte;
bool isWavingActive = false;
unsigned long waveStartTime = 0;


void setup() {
  Serial.begin(115200);    
  while (!Serial);         
  myServo.attach(servoPin);
  myServo.write(IDLE_ANGLE);
  Serial.println("Nano 33 LOT Servo Ready. Send 'W' to wave!");
}

//main loop
void loop() {
  // Check the serial port input
  if (Serial.available() > 0) {
    incomingByte = Serial.read();
    if (incomingByte == 'W' || incomingByte == 'w') {
      isWavingActive = true;
      waveStartTime = millis();
      myServo.write(WAVE_ANGLE);  // swing
      Serial.println("--- Received 'W'. Wave triggered ---");
    }
  }

  
  if (isWavingActive) {
    if (millis() - waveStartTime >= WAVE_DURATION) {
      myServo.write(IDLE_ANGLE);  // Return to the static angle
      isWavingActive = false;
      Serial.println("--- Wave finished ---");
    }
  }
}