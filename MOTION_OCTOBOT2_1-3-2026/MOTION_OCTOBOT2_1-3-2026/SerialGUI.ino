void SerialGUI() {

  // ================= PRIORITY RESET =================
  static bool rstPrev = HIGH;
  bool rstNow = digitalRead(RST);

  if ((rstPrev == HIGH && rstNow == LOW) || currentCommandGUI == "CMD_RST") {
    yaw_offset = yaw_raw;
    ZeroZ = true;

    XL = YL = yf = yb = yr = yl = 0;
    prevforward = prevback = prevsright = prevsleft = 0;
    maju1 = maju2 = mundur1 = mundur2 = 0;
    kanan1 = kanan2 = kiri1 = kiri2 = fwd = backw = sright = sleft = 0;
    t=0;
    jarak=0;
    elapsed =0;
    setState(NONE_STATE);
    stateStartTime = 0;
    
    reqZeroPressure = true;
    MOVSLOW = MOVFAST = false;
    MajuL = MundurL = KananL = KiriL = false;
//    resetPID();
    Stop();
    currentCommandGUI = "CMD_STOP";
    STATE_AUTO = 0;
  }
  rstPrev = rstNow;

  // ================= SERIAL =================
  if (Serial.available()) {
    cmdgui = Serial.readStringUntil('\n');
    cmdgui.trim();
    if (cmdgui.length() > 0) {
      lastCommandGUI = currentCommandGUI;
      currentCommandGUI = cmdgui;
    }
  }

  // ================= AUTO MODE (EDGE DETECTION) =================
  static bool autoPrev = false;
  bool autoNow = (digitalRead(AUTO) == LOW || currentCommandGUI == "CMD_AUTO");

  if (autoNow && !autoPrev) {
    // MASUK AUTO
    tAutoStart = millis();
    state = DIVE_0; 
  }

  if (!autoNow && autoPrev) {
    // KELUAR AUTO
    Stop();
    state = DIVE_0;
  }

  mode_autonomous = autoNow;
  autoPrev = autoNow;

  // ================= STATE =================
  handleAutonomousState();

  // ================= CMD CHANGE SAFETY =================
  if (currentCommandGUI != lastCommandGUI) {
    Stop();
    delay(15);
    lastCommandGUI = currentCommandGUI;
  }

  // ================= EKSEKUSI =================
  if (mode_autonomous) {
    autonomous();
    return;
  }

  if (currentCommandGUI == "CMD_STOP") {
    Stop();
    ZeroZ = false;
  }
  else if (currentCommandGUI == "CMD_MAJU") {
    MAJU(20, 0);
  }
  else if (currentCommandGUI == "CMD_MUNDUR") {
    MAJU(20, 180);
  }
  else if (currentCommandGUI == "CMD_NYELAM") {
    NyelamDiam(20, 0);
  }
  else if (currentCommandGUI == "CMD_SHIFT_KANAN") {
    NyelamDiam(20, 180);
//    kanan(20, 0, 0);
  }
  else if (currentCommandGUI == "CMD_SHIFT_KIRI") {
    kiri(20, 0, 0);
  }
  else if (currentCommandGUI == "CMD_RST_IMU") {
    resetIMU();
  }
}
