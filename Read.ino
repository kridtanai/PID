#define MAXVALUE 1000
unsigned int sensorValues[7];

void readPrivateF() {
  int i;
  for (i = 0; i < 7; i++) {
    sensorValues[i] = analogRead(front_pin[i]);
  }
}

void readCalibratedF() {
  readPrivateF();

  for (int i = 0; i < 7; i++) {

    unsigned int calmin = MIN_SENSOR_F[i];
    unsigned int calmax = MAX_SENSOR_F[i];
    unsigned int denominator = calmax - calmin;

    long x = 0;

    if (denominator != 0) {
      x = ((long)(sensorValues[i] - calmin) * 1000) / denominator;
    }

    if (x < 0) x = 0;
    if (x > 1000) x = 1000;

    sensorValues[i] = 1000 - x;
  }
}

void Read_eye() {
  while (1) {
    Serial.print(analogRead(62));
    Serial.print("\n");
    delay(100);
  }
}

void displayValueF(int calibrateTime) {
  int readMin[7] = { 0, 0, 0, 0, 0, 0, 0 };
  int readMax[7] = { 0, 0, 0, 0, 0, 0, 0 };


  for (int sens = 0; sens < 7; sens++) {
    readMin[sens] = 0;
    readMax[sens] = 1000;
  }
  Serial.println("Press RUN To Calibrate");

  Serial.println("Calibrating");
  for (int j = 0; j < calibrateTime; j++) {
    readPrivateF();
    for (int i = 0; i < 7; i++) {
      // set the max we found THIS time
      if (j == 0 || readMax[i] < sensorValues[i])
        readMax[i] = sensorValues[i];
      // set the min we found THIS time
      if (j == 0 || readMin[i] > sensorValues[i])
        readMin[i] = sensorValues[i];
    }
    delay(2);
  }
  Serial.println("Calibrated");
  Serial.print("\n");
  Serial.print("int MAX_SENSOR_F[7] = {");
  int i;
  for (i = 0; i < 7; i++) {
    Serial.print(readMax[i]);
    if (i != 6) Serial.print(",");
    else Serial.println("};");
  }
  Serial.print("int MIN_SENSOR_F[7] = {");
  for (i = 0; i < 7; i++) {
    Serial.print(readMin[i]);
    if (i != 6) Serial.print(",");
    else Serial.println("};");
  }
}

int readLineF(int keep_track, int noise_threshold) {
  unsigned char i, on_line = 0;
  unsigned long avg;          // this is for the weighted total, which is long
  unsigned int sum;           // this is for the denominator which is <= 64000
  static int last_value = 0;  // assume initially that the line is left.
  readCalibratedF();
  avg = 0;
  sum = 0;
  for (i = 0; i < 7; i++) {
    int value = sensorValues[i];  //////cambio de flanco
    if (value > keep_track) {
      on_line = 1;
    }
    if (value > noise_threshold) {  ///estaba en 50
      avg += (long)(value) * (i * 1000);
      sum += value;
    }
  }
  if (!on_line) {
    if (last_value < 3000)
      return 0;
    else
      return 6000;
  }
  last_value = avg / sum;
  return last_value;
}

void monitorSensorF() {
  while (1) {
    readCalibratedF();

    Serial.print("Pos = ");
    Serial.print(readLineF(220, 50));
    Serial.print("\t");

    for (int i = 0; i < 7; i++) {
      Serial.print(sensorValues[i]);
      Serial.print("\t");
    }

    Serial.println();
    delay(100);
  }
}
