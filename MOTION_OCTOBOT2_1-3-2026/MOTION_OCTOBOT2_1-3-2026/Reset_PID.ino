void ResetPID() {
  OutputR = 0;
  OutputL = 0;
  OutputYAWPPS = 0;
  OutputROLL = 0;
  OutputPITCH = 0;
  OutputNYELAM = 0;
  OutputYAW = 0;
  
  
  pidROLL.SetMode(MANUAL);
  pidPITCH.SetMode(MANUAL);
  pidNYELAM.SetMode(MANUAL);
  pidYAWPPS.SetMode(MANUAL);
  pidR.SetMode(MANUAL);
  pidL.SetMode(MANUAL);
  pidYAW.SetMode(MANUAL);

  pidROLL.SetMode(AUTOMATIC);
  pidPITCH.SetMode(AUTOMATIC);
  pidNYELAM.SetMode(AUTOMATIC);
  pidYAWPPS.SetMode(AUTOMATIC);
  pidR.SetMode(AUTOMATIC);
  pidL.SetMode(AUTOMATIC);
  pidYAW.SetMode(AUTOMATIC);


  
}
