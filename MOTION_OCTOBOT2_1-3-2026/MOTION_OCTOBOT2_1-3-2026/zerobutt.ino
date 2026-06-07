void checkZeroButton() {
  bool reading = digitalRead(ZERO_BTN_PIN);  // HIGH = lepas, LOW = ditekan

  if (reading != lastBtnReading) {
    lastDebounceTime = millis();
    lastBtnReading   = reading;
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    if (reading != lastBtnStable) {
      lastBtnStable = reading;

      // Deteksi transisi: tombol baru ditekan (HIGH -> LOW)
      if (lastBtnStable == LOW) {
        reqZeroPressure = true;  // minta set zero di loop utama
      }
    }
  }
}
