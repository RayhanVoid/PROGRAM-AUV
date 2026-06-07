void resetIMU() {
  Serial.println("RESET IMU...");

  // Kirim reset hardware
  WIRE1.beginTransmission(BNO055_ADDRESS);
  WIRE1.write(0x3F); // SYS_TRIGGER
  WIRE1.write(0x20); // RESET
  WIRE1.endTransmission();

  delay(800); // tunggu reboot

  if (!bno.begin()) {
    Serial.println("BNO055 tidak terdeteksi!");
    return;
  }

  delay(50);

  bno.setExtCrystalUse(true);

  Serial.println("IMU reboot, tunggu kalibrasi...");
}
