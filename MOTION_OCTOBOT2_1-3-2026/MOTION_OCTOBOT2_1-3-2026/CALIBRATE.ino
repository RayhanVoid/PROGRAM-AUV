void calibrateIMU() {
  uint8_t sys, gyro, accel, mag;

  Serial.println("Kalibrasi IMU... DIAMKAN ROBOT");
  unsigned long t0 = millis();

  while (true) {
    bno.getCalibration(&sys, &gyro, &accel, &mag);

    if (gyro == 3 && accel == 3) break;

    if (millis() - t0 > 15000) { // safety 15 detik
      Serial.println("Kalibrasi timeout, lanjut...");
      break;
    }

    delay(100);
  }

  Serial.println("IMU TERKALIBRASI");
}
