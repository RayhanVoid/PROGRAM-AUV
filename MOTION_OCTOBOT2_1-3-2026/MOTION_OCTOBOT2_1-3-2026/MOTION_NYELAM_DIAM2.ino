void NyelamDiam1(int setZ, int setyaw, int setpitch) {
  
  MajuL = false;
  MundurL = false;
  KananL = false;
  KiriL = false; 
  MOVSLOW = false;

//  int basespeedDR =  1508 + 33;
//  int basespeedDL =  1510 + 30;
//  int basespeedBR =  1512 + 33;
//  int basespeedBL =  1507 + 30;

   //==============THRUST BAWAH===========//
  int basespeedDR   =  1508 ; //DEPAN KANAN
  int basespeedDL   =  1510 ; //DEPAN KIRI
  int basespeedBR   =  1512 ; //BELAKANG KANAN
  int basespeedBL   =  1507 ; //BELAKANG KIRI
  //==============THRUST ATAS===========//
  int basespeedRXD  =  1509 ; //DEPAN KANAN
  int basespeedLXD  =  1507 ; //DEPAN KIRI
  int basespeedR    =  1467 ; //BELAKANG KANAN
  int basespeedL    =  1466 ; //BELAKANG 
  
  SetpointNYELAM = setZ;
  SetpointPITCH = setpitch;
  SetpointROLL = 0;
  SetpointYAW = setyaw;
  
  errorPitch = SetpointPITCHERR - InputPITCHERR;
  errorRoll  = SetpointROLL - InputROLL;

  pidYAW.Compute();
  pidNYELAM.Compute();
//  pidPITCH.Compute();
//  pidROLL.Compute();

//   ====== PID PITCH dengan toleransi ======
//  if (abs(errorPitch) > tolerancePitch) {
//    pidPITCH.Compute();
//  } else {
//    OutputPITCH = 0;
//  }

  // ====== PID ROLL dengan toleransi ======
//  if (abs(errorRoll) > toleranceRoll) {
//    pidROLL.Compute();  
//  } else {
//    OutputROLL = 0;
//  }

  // ====== Hitung kecepatan masing-masing thruster ======
  speedDR = basespeedDR + OutputNYELAM - OutputPITCH - OutputROLL - OutputYAW ;
  speedDL = basespeedDL + OutputNYELAM - OutputPITCH + OutputROLL + OutputYAW ;
  speedBR = basespeedBR + OutputNYELAM + OutputPITCH - OutputROLL + OutputYAW  ;
  speedBL = basespeedBL + OutputNYELAM + OutputPITCH + OutputROLL - OutputYAW  ;
  speedRXD  = basespeedRXD - OutputNYELAM + OutputPITCH + OutputROLL - OutputYAW ;
  speedLXD  = basespeedLXD - OutputNYELAM + OutputPITCH - OutputROLL + OutputYAW ;
  speedR    = basespeedR   + OutputNYELAM - OutputPITCH - OutputROLL - OutputYAW ;
  speedL    = basespeedL   + OutputNYELAM - OutputPITCH + OutputROLL + OutputYAW ;
  
  // ====== Batasi nilai PWM agar aman ======
  speedRXD  = constrain(speedRXD, 1508, 1900);
  speedLXD  = constrain(speedLXD, 1510, 1900);
  speedR  = constrain(speedR, 1100, 1467);
  speedL  = constrain(speedL, 1100, 1466);
  speedDR = constrain(speedDR, 1508, 1900);
  speedDL = constrain(speedDL, 1510, 1900);
  speedBR = constrain(speedBR, 1512, 1900);
  speedBL = constrain(speedBL, 1507, 1900);
  
  // ====== Kirim ke ESC ======
  thrusterRXD.writeMicroseconds(speedRXD);
  thrusterLXD.writeMicroseconds(speedLXD);
  thrusterR.writeMicroseconds(speedR);
  thrusterL.writeMicroseconds(speedL);
  thrusterDR.writeMicroseconds(speedDR);
  thrusterDL.writeMicroseconds(speedDL);
  thrusterBR.writeMicroseconds(speedBR);
  thrusterBL.writeMicroseconds(speedBL);
}
