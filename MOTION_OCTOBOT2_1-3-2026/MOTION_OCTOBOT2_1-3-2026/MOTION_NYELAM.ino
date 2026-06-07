void Nyelam(int SetZ) {

  int basespeedDR, basespeedDL, basespeedBR, basespeedBL;

  SetpointNYELAM = SetZ;
  SetpointPITCHERR = 0;
  SetpointROLL = 0;


//     ====== SWITCH TUNING KETIKA MAJU ======
//  if (MajuL) {
//    pidYAW.Compute();
//     basespeedDR =  1508 + 70;
//     basespeedDL =  1510 + 70;
//     basespeedBR =  1512 + 40;
//     basespeedBL =  1507 + 40;
//        pidNYELAM.SetTunings(0.6 , 0.0, 0.0);
//        pidYAW.SetTunings(1.2, 0.0, 0.0); //default
//        pidPITCH.SetTunings(1.0, 0.0, 0.0); //==MAJU_BIASA==//
//        pidROLL.SetTunings(3.0, 0.0, 0.0);
//  } else if (MOVFAST) {
//    //pidNYELAM.SetTunings(0.0, 0.0, 0.0);
//    pidPITCH.SetTunings(0.0, 0.0, 0.0); //==MAJU_CEPAT==//
//    pidROLL.SetTunings(0.0, 0.0, 0.0);
//  } else {
//    pidYAW.SetTunings(KpYAW, KiYAW, KdYAW); //default
//    pidNYELAM.SetTunings(KpNYELAM, KiNYELAM, KdNYELAM); //default
//    pidPITCH.SetTunings(KpPITCH, KiPITCH, KdPITCH); //default
//    pidROLL.SetTunings(KpROLL, KiROLL, KdROLL); //default
//  }

  // Hitung PID
  pidNYELAM.Compute();
  pidYAW.Compute();

  //   Error pitch & roll
  errorPitch = SetpointPITCHERR - InputPITCHERR;
  errorRoll  = SetpointROLL - InputROLL;

  // PID PITCH
  if (abs(errorPitch) > tolerancePitch)
    pidPITCH.Compute();
  else
    OutputPITCH = 0;

//  // PID ROLL
//  if (abs(errorRoll) > toleranceRoll)
//    pidROLL.Compute();
//  else
//    OutputROLL = 0;

  // ====== MIXING MOTOR Z ======
    speedDR = basespeedDR + OutputNYELAM - OutputPITCH + OutputYAW - OutputROLL ;
    speedDL = basespeedDL + OutputNYELAM - OutputPITCH - OutputYAW + OutputROLL ;
  //  speedBR = 1556 + OutputNYELAM + OutputPITCH - OutputROLL;
  //  speedBL = 1549 + OutputNYELAM + OutputPITCH + OutputROLL;
    speedBR = basespeedBR + OutputNYELAM - OutputYAW  ;
    speedBL = basespeedBL + OutputNYELAM + OutputYAW ;

  

  speedDR = constrain(speedDR, 1508, 1900);
  speedDL = constrain(speedDL, 1510, 1900);
  speedBR = constrain(speedBR, 1512, 1900);
  speedBL = constrain(speedBL, 1507, 1900);
//  speedR = constrain(speedR, 1100, 1900);
//  speedL = constrain(speedL, 1100, 1900);

  thrusterDR.writeMicroseconds(speedDR);
  thrusterDL.writeMicroseconds(speedDL);
  thrusterBR.writeMicroseconds(speedBR);
  thrusterBL.writeMicroseconds(speedBL);
//  thrusterR.writeMicroseconds(speedR);
//  thrusterL.writeMicroseconds(speedL);
}
