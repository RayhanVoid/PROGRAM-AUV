void bacaIMU() {
 
  
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);

  yaw_raw = euler.x();
  yawl = euler.x();
  roll = euler.y();
  pitch = euler.z();
  pitchl = euler.z();

   // Konversi yaw ke radian untuk perhitungan posisi global
  orientation = radians(yaw);

//  
//  if (pitch < 0)
//  pitch = 360 + pitch;
//  else
//  pitch = pitch;

  yaw = yaw_raw - yaw_offset;
  // Konversi yaw ke -180 – 180
  if (yaw > 180.0) yaw -= 360.0;
  if (yaw < -180.0) yaw += 360.0;

  
  InputYAWERR = yaw;
  InputPITCHERR = pitch;
  InputROLL = roll;
//  InputYAW = yaw;

  pidYAWERR.Compute();
  pidPITCHERR.Compute();

      // Normalisasi YAW agar tetap di -180 sampai +180
    if (OutputYAWERR > 180) {
      OutputYAWERR -= 360;
    }
    else if (OutputYAWERR < -180) {
      OutputYAWERR += 360;
    }


   // Normalisasi PITCH agar tetap di -180 sampai +180
    if (OutputPITCHERR > 180) {
      OutputPITCHERR -= 360;
    }
    else if (OutputPITCHERR < -180) {
      OutputPITCHERR += 360;
    }

//    uint8_t sys, gyro, accel, mag;
//    bno.getCalibration(&sys, &gyro, &accel, &mag);
//    OutputYAWERR = OutputYAWERR - yaw_offset;

    InputPITCH = OutputPITCHERR;
    InputYAWPPS =  OutputYAWERR;
    InputYAW = OutputYAWERR;

    

}
