void MAJU_TES(int setZ, int setyaw, int setpitch) {
  
  MajuL = false;
  MundurL = false;
  KananL = false;
  KiriL = false; 
  MOVSLOW = false;
  

  SetpointNYELAM = 21;
  SetpointPITCHERR = setpitch;
  SetpointROLL = 0;
  SetpointYAWERR = setyaw;

  errorPitch = SetpointPITCHERR - InputPITCHERR;
  errorRoll  = SetpointROLL - InputROLL;

  pidYAW.Compute();
  pidNYELAM.Compute();
//  pidPITCH.Compute();
//  pidROLL.Compute();

  // ====== PID PITCH dengan toleransi ======
  if (abs(errorPitch) > tolerancePitch) {
    pidPITCH.Compute();
  } else {
    OutputPITCH = 0;
  }

  // ====== PID ROLL dengan toleransi ======
//  if (abs(errorRoll) > toleranceRoll) {
//    pidROLL.Compute();  
//  } else {
//    OutputROLL = 0;
//  }

  // ====== Hitung kecepatan masing-masing thruster ======
  speedDR = 1564 + OutputNYELAM - OutputPITCH - OutputROLL ;
  speedDL = 1550 + OutputNYELAM - OutputPITCH + OutputROLL ;
  speedBR = 1539 + OutputNYELAM + OutputPITCH - OutputROLL;
  speedBL = 1520 + OutputNYELAM + OutputPITCH + OutputROLL;
//  speedR  = 1500 - OutputYAW;
//  speedL  = 1500 + OutputYAW;
  speedRXD  = 1500 + OutputYAW;
  speedLXD  = 1500 - OutputYAW;
  
  // ====== Batasi nilai PWM agar aman ======
//  speedR  = constrain(speedR, 1100, 1900);
//  speedL  = constrain(speedL, 1100, 1900);
  speedRXD  = constrain(speedRXD, 1500, 1900);
  speedLXD  = constrain(speedLXD, 1500, 1900);
  speedDR = constrain(speedDR, 1500, 1900);
  speedDL = constrain(speedDL, 1500, 1900);
  speedBR = constrain(speedBR, 1500, 1900);
  speedBL = constrain(speedBL, 1500, 1900);
  
  // ====== Kirim ke ESC ======
  thrusterDR.writeMicroseconds(speedDR);
  thrusterDL.writeMicroseconds(speedDL);
  thrusterBR.writeMicroseconds(speedBR);
  thrusterBL.writeMicroseconds(speedBL);
//  thrusterR.writeMicroseconds(speedR);
//  thrusterL.writeMicroseconds(speedL);
  thrusterRXD.writeMicroseconds(speedRXD);
  thrusterLXD.writeMicroseconds(speedLXD);
}
