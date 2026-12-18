#include<Wire.h>

unsigned int Position = 0;
int leftPower, rightPower;
int error, last_error;
int PIDValue;

void mc(int speedL, int speedR) {
  constrain(speedL, -255, 255);
  constrain(speedR, -255, 255);

  if (speedL >= 0) {
    digitalWrite(Ain1, HIGH);
    digitalWrite(Ain2, LOW);
    analogWrite(PwmA, speedL);
  } else {
    digitalWrite(Ain1, LOW);
    digitalWrite(Ain2, HIGH);
    analogWrite(PwmA, speedL * -1);
  }
  if (speedR >= 0) {
    digitalWrite(Cin1, HIGH);
    digitalWrite(Cin2, LOW);
    analogWrite(PwmC, speedR);
  } else {
    digitalWrite(Cin1, LOW);
    digitalWrite(Cin2, HIGH);
    analogWrite(PwmC, speedR * -1);
  }
}

void mct(int speed_L, int speed_R, int t) {
  long looptime;
  looptime = millis();
  while (millis() - looptime <= t) {
    mc(speed_L, speed_R);
  }
  stop();
}

void stop() {
  digitalWrite(Ain1, HIGH);
  digitalWrite(Ain2, HIGH);
  analogWrite(PwmA, 255);
  digitalWrite(Cin1, HIGH);
  digitalWrite(Cin2, HIGH);
  analogWrite(PwmC, 255);
}

void yt(int t) {
  digitalWrite(Ain1, HIGH);
  digitalWrite(Ain2, HIGH);
  analogWrite(PwmA, 255);
  digitalWrite(Cin1, HIGH);
  digitalWrite(Cin2, HIGH);
  analogWrite(PwmC, 255);
  delay(t);
}

void stdPID(int BaseSpeed, float Kp, float Kd) {
  Position = readLineF(220, 50);
  int error = Position - 3000;
  PIDValue = (Kp * error) + (Kd * (error - last_error));
  last_error = error;
  if (PIDValue > BaseSpeed) PIDValue = BaseSpeed;
  if (PIDValue < -BaseSpeed) PIDValue = -BaseSpeed;
  leftPower = BaseSpeed + PIDValue;
  rightPower = BaseSpeed - PIDValue;
  if (leftPower >= 255) leftPower = 255;
  if (leftPower < 0) leftPower = -120;
  if (rightPower >= 255) rightPower = 255;
  if (rightPower < 0) rightPower = -120;
  mc(leftPower, rightPower);
}
