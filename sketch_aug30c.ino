#include <AccelStepper.h>

#define M1IN1 18
#define M1IN2 19
#define M1IN3 21
#define M1IN4 22

#define M2IN1 4
#define M2IN2 5
#define M2IN3 6
#define M2IN4 7

AccelStepper stepperM1(AccelStepper::FULL4WIRE, M1IN1, M1IN3, M1IN2, M1IN4);
AccelStepper stepperM2(AccelStepper::FULL4WIRE, M2IN1, M2IN3, M2IN2, M2IN4);

String inputMessage = ""; 

void setup() {
  Serial.begin(9600);
  stepper.setMaxSpeed(500);      
  stepper.setAcceleration(200);  
  Serial.println("Stepper ready. Enter a number of steps:");
}

void loop() {
  if (Serial.available() > 0) {
    inputMessage = Serial.readStringUntil('\n'); 
    Serial.println("You said: " + inputMessage); 
  }

  if (inputMessage.length() > 0){
    processCommand(inputMessage);
  }

  stepper.run();
}

void processCommand(String msg) {
  // Split the string by colon (:)
  int firstColon = msg.indexOf(':');
  int secondColon = msg.indexOf(':', firstColon + 1);
  int thirdColon = msg.indexOf(':', secondColon + 1);

  if (firstColon == -1 || secondColon == -1 || thirdColon == -1) {
    Serial.println("Invalid format. Expected CMD:MOTORID:DIRECTION:STEPS");
    return;
  }

  String cmd = msg.substring(0, firstColon);
  String motorID = msg.substring(firstColon + 1, secondColon);
  String direction = msg.substring(secondColon + 1, thirdColon);
  String stepsStr = msg.substring(thirdColon + 1);

  long steps = stepsStr.toInt();

  Serial.print("CMD: "); Serial.println(cmd);
  Serial.print("MOTORID: "); Serial.println(motorID);
  Serial.print("DIRECTION: "); Serial.println(direction);
  Serial.print("STEPS: "); Serial.println(steps);

  if (cmd == "MOVE") {
    executeCommand(motorID, direction, steps);
  } else {
    Serial.println("Unknown command!");
  }

  Serial.println("ACK");
}

void executeCommand(String motorID, String direction, long steps) {
  AccelStepper* targetMotor = nullptr;

  if (motorID == "1") targetMotor = &stepperM1;
  else if (motorID == "2") targetMotor = &stepperM2;
  else {
    Serial.println("Invalid motor ID!");
    return;
  }

  if (direction == "FWD") {
    targetMotor->moveTo(targetMotor->currentPosition() + steps);
  }
  else if (direction == "BWD") {
    targetMotor->moveTo(targetMotor->currentPosition() - steps);
  }
  else {
    Serial.println("Invalid direction!");
  }
}
