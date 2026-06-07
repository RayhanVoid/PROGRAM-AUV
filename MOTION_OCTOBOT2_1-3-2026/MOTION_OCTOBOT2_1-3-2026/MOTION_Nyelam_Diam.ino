void NyelamDiam(int setZ, int setyaw) {

 setState(NYELAMDIAM_STATE);

  elapsed = millis() - stateStartTime;
  
  MajuL = false;
  MundurL = false;
  KananL = false;
  KiriL = false; 
  MOVSLOW = false;
  MOVFAST = false;
  MajuSR = false;
  MajuSL = false;

  int basespeedDR =  1508 + 40;
  int basespeedDL =  1510 + 40;
  int basespeedBR =  1512 + 40;
  int basespeedBL =  1507 + 40;
  int basespeedRXD  =  1509 ; //DEPAN KANAN
  int basespeedLXD  =  1507 ; //DEPAN KIRI
  
  SetpointNYELAM = setZ;
  SetpointPITCHERR = 0;
  SetpointROLL = 0;
  SetpointYAWERR = setyaw;

  errorPitch = SetpointPITCHERR - InputPITCHERR;
  errorRoll  = SetpointROLL - InputROLL;

  pidYAW.Compute();
  pidNYELAM.Compute();

//   ====== PID PITCH dengan toleransi ======
  if (abs(errorPitch) > tolerancePitch) {
    pidPITCH.Compute();
  } else {
    OutputPITCH = 0;
  }

///   ====== PID ROLL dengan toleransi ======
  if (abs(errorRoll) > toleranceRoll) {
    pidROLL.Compute();  
  } else {
    OutputROLL = 0;
  }

  // ====== Hitung kecepatan masing-masing thruster ======
  speedDR   = basespeedDR + OutputNYELAM - OutputPITCH - OutputROLL + OutputYAW + TRIMDR ;
  speedDL   = basespeedDL + OutputNYELAM - OutputPITCH + OutputROLL - OutputYAW + TRIMDL  ;
  speedBR   = basespeedBR + OutputNYELAM + OutputPITCH - OutputROLL - OutputYAW + TRIMBR;
  speedBL   = basespeedBL + OutputNYELAM + OutputPITCH + OutputROLL + OutputYAW + TRIMBL;
  speedRXD  = basespeedRXD + OutputYAW;
  speedLXD  = basespeedLXD - OutputYAW;
  speedR  = 1468 + OutputYAW;
  speedL  = 1468 - OutputYAW;
  
  // ====== Batasi nilai PWM agar aman ======

  speedDR   = constrain(speedDR, 1508, 1900);
  speedDL   = constrain(speedDL, 1510, 1900);
  speedBR   = constrain(speedBR, 1512, 1900);
  speedBL   = constrain(speedBL, 1507, 1900);
  speedRXD  = constrain(speedRXD, 1509, 1900);
  speedLXD  = constrain(speedLXD, 1507, 1900);
  speedR  = constrain(speedR, 1100, 1468);
  speedL  = constrain(speedL, 1100, 1468);
  
  // ====== Kirim ke ESC ======
  thrusterDR.writeMicroseconds(speedDR);
  thrusterDL.writeMicroseconds(speedDL);
  thrusterBR.writeMicroseconds(speedBR);
  thrusterBL.writeMicroseconds(speedBL);
  thrusterRXD.writeMicroseconds(speedRXD);
  thrusterLXD.writeMicroseconds(speedLXD);
  thrusterR.writeMicroseconds(speedR);
  thrusterL.writeMicroseconds(speedL);
}
