void toggleThruster() {
  unsigned long now = millis();
  if (now - lastPressTime > 2000) { // debounce
    thrusterActive = !thrusterActive;
    if (thrusterActive) {
      Serial.println("Thruster AKTIF ✅");
    } else {
      Serial.println("Thruster NONAKTIF ⛔");
      thrusterR.writeMicroseconds(1500);
      thrusterL.writeMicroseconds(1500);
      
    }
    lastPressTime = now;
  }
}
