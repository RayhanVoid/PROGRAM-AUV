void countPulseDown() {
  unsigned long now = millis();
  if (now - lastPressTime > 1000) {
    nilX -= 100;
    if (nilX < 1100) nilX = 1100;
    Serial.print("Speed turun: "); Serial.println(nilX);
    lastPressTime = now;
  }
}
