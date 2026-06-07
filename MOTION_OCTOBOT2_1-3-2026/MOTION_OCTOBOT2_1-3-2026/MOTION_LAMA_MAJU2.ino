//void MAJU2(int SetZ, int setYAW) {
//
//MOVSLOW = false;
//MOVFAST = true;
//MajuL = true;
//MundurL = false;
//KananL = false;
//KiriL = false; 
//MajuSR = false;
//MajuSL = false;
//
//  SetpointNYELAM = SetZ;
//  SetpointPITCHERR = 0;
//  SetpointROLL = 0;
//  SetpointYAWERR = setYAW;
//
//    //==============THRUST ATAS===========//
//  int basespeedRXD  =  1509 + 270; //DEPAN KANAN
//  int basespeedLXD  =  1507 + 270; //DEPAN KIRI
//  int basespeedR    =  1510 + 50; //BELAKANG KANAN
//  int basespeedL    =  1510 + 50; //BELAKANG KIRI
//
//  //==============THRUST BAWAH===========//
//  int basespeedDR   =  1508 + 380; //DEPAN KANAN
//  int basespeedDL   =  1510 + 380; //DEPAN KIRI
//  int basespeedBR   =  1512 + 150; //BELAKANG KANAN
//  int basespeedBL   =  1507 + 150; //BELAKANG KIRI
//  
//
//  //====== SWITCH TUNING KETIKA MAJU ======
//  if (MOVFAST) {
//   pidNYELAM.SetTunings(10.0 , 0.0, 8.6);
////     pidYAW.SetTunings(0.8, 0.0, 0.0); 
//     pidPITCH.SetTunings(16.0, 0.0, 15.5); //==MAJU_BIASA==//
//     pidNYELAM.SetOutputLimits(-80, 50);
////     pidROLL.SetTunings(3.0, 0.0, 0.0);
//  } else {
//  pidNYELAM.SetTunings(KpNYELAM, KiNYELAM, KdNYELAM); //default
////    pidYAW.SetTunings(KpYAW, KiYAW, KdYAW); //default
//    pidPITCH.SetTunings(KpPITCH, KiPITCH, KdPITCH); //default
////    pidROLL.SetTunings(KpROLL, KiROLL, KdROLL); //default
//pidNYELAM.SetOutputLimits(-50, 50);
//  }
//
//  // Hitung PID
//  pidNYELAM.Compute();
//  pidYAW.Compute();
//
//  //   Error pitch & roll
//  errorPitch = SetpointPITCHERR - InputPITCHERR;
//  errorRoll  = SetpointROLL - InputROLL;
//
//  // PID PITCH
//  if (abs(errorPitch) > tolerancePitch)
//    pidPITCH.Compute();
//  else
//    OutputPITCH = 0;
//
////  // PID ROLL
////  if (abs(errorRoll) > toleranceRoll)
////    pidROLL.Compute();
////  else
////    OutputROLL = 0;
//
//// ======================= MIXING MOTOR Z =============================//
//
//  //==============THRUST ATAS===========//  
//    speedRXD = basespeedRXD + OutputYAW + OutputPITCH;
//    speedLXD = basespeedLXD - OutputYAW + OutputPITCH;
//    speedR   = basespeedR + OutputYAW;
//    speedL   = basespeedL - OutputYAW;
//  
//  //==============THRUST BAWAH===========//
//    speedDR  = basespeedDR + OutputNYELAM - OutputPITCH + OutputYAW - OutputROLL + TRIMDR ;
//    speedDL  = basespeedDL + OutputNYELAM - OutputPITCH - OutputYAW + OutputROLL + TRIMDL ;
//    speedBR  = basespeedBR + OutputNYELAM - OutputYAW + TRIMBR;
//    speedBL  = basespeedBL + OutputNYELAM + OutputYAW + TRIMBL;
//    
//  
//    
//  //==============THRUST ATAS===========//  
//    speedRXD = constrain(speedRXD, 1509, 1900);
//    speedLXD = constrain(speedLXD, 1507, 1900);
//    speedR   = constrain(speedR, 1510, 1900);
//    speedL   = constrain(speedL, 1510, 1900);
//   
//  //==============THRUST BAWAH===========//
//    speedDR  = constrain(speedDR, 1508, 1900);
//    speedDL  = constrain(speedDL, 1510, 1900);
//    speedBR  = constrain(speedBR, 1512, 1900);
//    speedBL  = constrain(speedBL, 1507, 1900);
//
//    
//
//  //==============THRUST ATAS===========//
//    thrusterRXD.writeMicroseconds(speedRXD);
//    thrusterLXD.writeMicroseconds(speedLXD);
//    thrusterR.writeMicroseconds(speedR);
//    thrusterL.writeMicroseconds(speedL);  
//    
//  //==============THRUST BAWAH===========//
//    thrusterDR.writeMicroseconds(speedDR);
//    thrusterDL.writeMicroseconds(speedDL);
//    thrusterBR.writeMicroseconds(speedBR);
//    thrusterBL.writeMicroseconds(speedBL);
//    
//}
