#include <Servo.h>

Servo servoBase;
Servo servoArm;

int ServoBasePin = 7;
int ServoArmPin = 8;
const int VRX = A5;
const int VRY = A4;
const int SW = 2;

int greenLed = 6;
int redLed = 5;

int pos = 90;
int posArm = 90;

void setup(){
  servoBase.attach(ServoBasePin, 500, 2500);
  servoArm.attach(ServoArmPin, 50, 2500);
  Serial.begin(9600);

  pinMode(SW, INPUT_PULLUP);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  servoBase.write(pos);
  servoArm.write(posArm);

  delay(500);

  analogWrite(redLed, 0);
  analogWrite(greenLed, 0);
}

void loop(){
  int VRXval = analogRead(VRX);
  int VRYval = analogRead(VRY);

  int SWval = digitalRead(SW);

  //////////////// LEFT/RIGHT //////////////////////////

  if(VRYval>=530){
    int prevPos = pos;
    pos = constrain(pos + 5, 0, 180);

    if(pos!=prevPos){
      servoBase.write(pos);
      analogWrite(greenLed, 100);
    } else if(pos==prevPos){
      analogWrite(greenLed, 0);
    }
    delay(50);
  }else{
    analogWrite(greenLed, 0);
  }

  if(VRYval<=518){
    int prevPos = pos;
    pos = constrain(pos - 5, 0, 180);

    if(pos!=prevPos){
      servoBase.write(pos);
      analogWrite(redLed, 100);
    }else if (pos==prevPos){
      analogWrite(redLed, 0);
    }
    delay(50);
  } else{
    analogWrite(redLed, 0);
  }

  ////////////////////// UP/DOWN //////////////////////////////

  Serial.println(VRXval);
  if (VRXval>=530){
    int prevPosArm = posArm;
    posArm = constrain(posArm + 5, 0, 180);

    if(posArm!=prevPosArm){
      servoArm.write(posArm);
      analogWrite(greenLed, 100);
      delay(50);
    } else if(posArm==prevPosArm){
      analogWrite(greenLed, 0);
    }
  } else{
    analogWrite(greenLed, 0);
  }

  if (VRXval<=500){
    int prevPosArm = posArm;
    posArm = constrain(posArm - 5, 0, 180);

    if(posArm!=prevPosArm){
      servoArm.write(posArm);
      analogWrite(redLed, 100);
      delay(50);
    } else if(posArm==prevPosArm){
      analogWrite(redLed, 0);
    } else{
      analogWrite(redLed, 0);
    }
  }

  ////////////////////// BUTTON CLICK /////////////////////////

    if (SWval == LOW) {
    bool moved = false;

    if (pos < 90) {
      pos = min(pos + 5, 90);
      moved = true;
    } else if (pos > 90) {
      pos = max(pos - 5, 90);
      moved = true;
    }

    if (posArm < 90) {
      posArm = min(posArm + 5, 90);
      moved = true;
    } else if (posArm > 90) {
      posArm = max(posArm - 5, 90);
      moved = true;
    }

    servoBase.write(pos);
    servoArm.write(posArm);

    if (moved) {
      analogWrite(redLed, 100);
      analogWrite(greenLed, 100);
      delay(50);
      analogWrite(redLed, 0);
      analogWrite(greenLed, 0);
      delay(50);
    } else {
      analogWrite(redLed, 0);
      analogWrite(greenLed, 0);
    }
  }

}