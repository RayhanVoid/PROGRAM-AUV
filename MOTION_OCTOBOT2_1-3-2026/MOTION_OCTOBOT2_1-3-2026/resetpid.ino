void resetPID() {
  pidYAW.SetMode(MANUAL);
  pidYAWERR.SetMode(MANUAL);
  pidPITCH.SetMode(MANUAL);
  pidROLL.SetMode(MANUAL);
  pidNYELAM.SetMode(MANUAL);

  pidYAW.SetMode(AUTOMATIC);
  pidYAWERR.SetMode(AUTOMATIC);
  pidPITCH.SetMode(AUTOMATIC);
  pidROLL.SetMode(AUTOMATIC);
  pidNYELAM.SetMode(AUTOMATIC);
}
