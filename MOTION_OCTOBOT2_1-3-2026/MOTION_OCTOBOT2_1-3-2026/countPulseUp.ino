void countPulseUp() {
  unsigned long now = millis();
  if (now - lastPressTime > 1000) {
    nilX += 100;
    if (nilX > 1900) nilX = 1900;
    Serial.print("Speed naik: "); Serial.println(nilX);
    lastPressTime = now;
  }
}
