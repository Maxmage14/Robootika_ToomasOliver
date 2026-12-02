#include "DFRobot_BMI160.h"

DFRobot_BMI160 bmi160;
const int8_t i2c_addr = 0x69; // Use 0x68 if your SDO pin is connected to GND

void setup(){
  Serial.begin(115200);
  while(!Serial); // Wait for serial monitor to open
  delay(100);

  Serial.println("Initializing BMI160...");

  // Perform soft reset
  if (bmi160.softReset() != BMI160_OK){
    Serial.println("BMI160 reset failed!");
    while(1);
  }

  // Initialize I2C communication with the sensor
  if (bmi160.I2cInit(i2c_addr) != BMI160_OK){
    Serial.println("BMI160 initialization failed! Check wiring.");
    while(1);
  }

  Serial.println("BMI160 Initialized successfully!");
  Serial.println("Format: Gyro X, Y, Z (rad/s) \t Accel X, Y, Z (g)");
}

void loop(){
  int16_t accelGyro[6] = {0};
  
  // Read gyro and accelerometer data
  int rslt = bmi160.getAccelGyroData(accelGyro);
  
  if(rslt == 0){
    // Print Gyroscope data (first 3 values)
    for(int i = 0; i < 6; i++){
      if(i < 3){
        // Gyro data converted to radians per second
        Serial.print(accelGyro[i] * 3.14 / 180.0, 4);
      } else {
        // Accelerometer data converted to g-force
        Serial.print(accelGyro[i] / 16384.0, 4);
      }
      Serial.print("\t");
    }
    Serial.println();
  } else {
    Serial.println("Failed to read sensor data!");
  }
  
  delay(100);
}