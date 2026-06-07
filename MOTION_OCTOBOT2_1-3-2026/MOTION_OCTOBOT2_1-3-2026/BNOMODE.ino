void writeBNO055Mode(uint8_t mode) {
  WIRE1.beginTransmission(BNO055_ADDRESS);
  WIRE1.write(BNO055_OPR_MODE_ADDR);
  WIRE1.write(mode);
  WIRE1.endTransmission();
  delay(30);   // WAJIB, BNO055 butuh waktu
}
