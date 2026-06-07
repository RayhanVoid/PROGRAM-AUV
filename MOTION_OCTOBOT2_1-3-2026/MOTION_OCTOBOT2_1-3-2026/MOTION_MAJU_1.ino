void MAJU(int SetZ, int setYAW) {
  
  setState(MAJU_STATE);
  elapsed = millis() - stateStartTime;
  
MOVSLOW = true;
MOVFAST = false;
MajuL = true;
MundurL = false;
KananL = false;
KiriL = false; 
MajuSR = false;
MajuSL = false;

  SetpointNYELAM = SetZ;
  SetpointPITCHERR = 0;
  SetpointROLL = 0;
  SetpointYAWERR = setYAW;

    //==============THRUST ATAS===========//
  int basespeedRXD  =  1509 + 60; //DEPAN KANAN
  int basespeedLXD  =  1507 + 60; //DEPAN KIRI
  int basespeedR    =  1510 + 60; //BELAKANG KANAN
  int basespeedL    =  1510 + 60; //BELAKANG KIRI

  //==============THRUST BAWAH===========//
  int basespeedDR   =  1508 + 93; //DEPAN KANAN
  int basespeedDL   =  1510 + 90; //DEPAN KIRI
  int basespeedBR   =  1468 - 63; //BELAKANG KANAN
  int basespeedBL   =  1465 - 60; //BELAKANG KIRI
  

  //====== SWITCH TUNING KETIKA MAJU ======
  if (MOVSLOW) {
   pidNYELAM.SetTunings(2.0 , 0.0, 0.6);
//     pidYAW.SetTunings(0.8, 0.0, 0.0); 
     pidPITCH.SetTunings(1.2, 0.0, 1.0); //==MAJU_BIASA==//
     pidROLL.SetTunings(5.0, 0.0, 0.0);
  } else {
  pidNYELAM.SetTunings(KpNYELAM, KiNYELAM, KdNYELAM); //default
//    pidYAW.SetTunings(KpYAW, KiYAW, KdYAW); //default
    pidPITCH.SetTunings(KpPITCH, KiPITCH, KdPITCH); //default
    pidROLL.SetTunings(KpROLL, KiROLL, KdROLL); //default
  }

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

  // PID ROLL
  if (abs(errorRoll) > toleranceRoll)
    pidROLL.Compute();
  else
    OutputROLL = 0;

// ======================= MIXING MOTOR Z =============================//

 
  //==============THRUST ATAS===========//  
    speedRXD = basespeedRXD + OutputYAW + OutputPITCH + OutputROLL ;
    speedLXD = basespeedLXD - OutputYAW + OutputPITCH - OutputROLL ;
    speedR   = basespeedR + OutputNYELAM + OutputYAW + OutputPITCH - OutputROLL ;
    speedL   = basespeedL + OutputNYELAM - OutputYAW + OutputPITCH + OutputROLL ;
  
  //==============THRUST BAWAH===========//
    speedDR  = basespeedDR + OutputNYELAM - OutputPITCH + OutputYAW  + TRIMDR ;
    speedDL  = basespeedDL + OutputNYELAM - OutputPITCH - OutputYAW  + TRIMDL ;
    speedBR  = basespeedBR - OutputYAW  + TRIMBR;
    speedBL  = basespeedBL + OutputYAW  + TRIMBL;
    
  
    
  //==============THRUST ATAS===========//  
    speedRXD = constrain(speedRXD, 1509, 1900);
    speedLXD = constrain(speedLXD, 1507, 1900);
    speedR   = constrain(speedR, 1510, 1900);
    speedL   = constrain(speedL, 1510, 1900);
   
  //==============THRUST BAWAH===========//
    speedDR  = constrain(speedDR, 1508, 1900);
    speedDL  = constrain(speedDL, 1510, 1900);
    speedBR  = constrain(speedBR, 1100, 1468);
    speedBL  = constrain(speedBL, 1100, 1465);

    

  //==============THRUST ATAS===========//
    thrusterRXD.writeMicroseconds(speedRXD);
    thrusterLXD.writeMicroseconds(speedLXD);
    thrusterR.writeMicroseconds(speedR);
    thrusterL.writeMicroseconds(speedL);  
    
  //==============THRUST BAWAH===========//
    thrusterDR.writeMicroseconds(speedDR);
    thrusterDL.writeMicroseconds(speedDL);
    thrusterBR.writeMicroseconds(speedBR);
    thrusterBL.writeMicroseconds(speedBL);
    
}
