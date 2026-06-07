void handleAutonomousState() {

  if (mode_autonomous && !autoStarted) {
    tAutoStart = millis();   // catat waktu mulai autonomous
    autoStarted = true;
  }

  if (!mode_autonomous) {
    autoStarted = false;    // reset flag saat keluar autonomous
  }
}
