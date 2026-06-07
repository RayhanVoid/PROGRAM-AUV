void monitor1(){
//   Serial.print("ARM: "); Serial.print(thrusterActive);
//  Serial.print("pich:");
//  Serial.print(yaw);
//  Serial.print("|| pid:");
//  Serial.print(OutputYAW);
//  Serial.print(" | R: "); Serial.print(freqR);
//  Serial.print(" | L: "); Serial.println(freqL);
//  Serial.print(" | BR: "); Serial.print(speedBR);
//  Serial.print(" | BL: "); Serial.println(speedBL);


  Serial.print("YAW: "); Serial.println(yaw);
  Serial.print(" | OutputYAWERR: "); Serial.println(OutputYAW);
  Serial.print(" | OUTPPS: "); Serial.print(OutputR); Serial.print(" // ");Serial.print(OutputL);
  Serial.print(" | SETR: "); Serial.print(SetpointR);
  Serial.print(" | SETL: "); Serial.print(SetpointL);
  Serial.print(" | PWML: "); Serial.println(speedL);
  Serial.print(" | PWMR: "); Serial.println(speedR);
  Serial.print(" | PWMLXD: "); Serial.println(speedLXD);
  Serial.print(" | PWMRXD: "); Serial.println(speedRXD);
  Serial.print(" | PWMDL: "); Serial.println(speedDL);
  Serial.print(" | PWMDR: "); Serial.println(speedDR);
  Serial.print(" | PWMBL: "); Serial.println(speedBL);
  Serial.print(" | PWMBR: "); Serial.println(speedBR);
  

//  // === Kirim data ke serial ===
//  Serial.print("MAJU:");
//  Serial.print(111);
//  Serial.print(" MUNDUR:");
//  Serial.print(222);
//  Serial.print(" SHFT_KANAN:");
//  Serial.print(333);
//  Serial.print(" SHFT_KIRI:");
//  Serial.println(444);
//
//  Serial.print("ROLL:");
//  Serial.print(roll);
//  Serial.print(" PITCH:");
//  Serial.print(pitch);
//  Serial.print(" YAW:");
//  Serial.print(yaw);
//  Serial.print(" PRESS:");
//  Serial.println(888);
//
//  Serial.print("BATERAI1:");
//  Serial.println(5);
//  Serial.print("BATERAI2:");
//  Serial.println(12);



  
  

//  Serial.print(" | YAW: "); Serial.print(yaw);
//  Serial.print(" | PITCH: "); Serial.print(pitch);
//  Serial.print(" | ROLL: "); Serial.print(roll);
//  Serial.print(" | Z: "); Serial.print(FilteredDistance);
//  Serial.print(" | OUTPPS: "); Serial.print(OutputR);Serial.print(" // ");Serial.print(OutputL);
//  Serial.print(" | SETR: "); Serial.print(SetpointR);
//  Serial.print(" | SETL: "); Serial.print(SetpointL);
//  Serial.print(" | PWMR: "); Serial.print(speedR);
//  Serial.print(" | PWML: "); Serial.println(speedL);



//  Serial.print("ARM: "); Serial.print(thrusterActive);
//  Serial.print(" | PWMR: "); Serial.print(speedR);
//  Serial.print(" | PWML: "); Serial.print(speedL);
//  Serial.print(" | SETR: "); Serial.print(SetpointR);
//  Serial.print(" | SETL: "); Serial.print(SetpointL);
//  Serial.print(" | OUTR: "); Serial.print(OutputR);
//  Serial.print(" | OUTL: "); Serial.print(OutputL);
//  Serial.print(" | OUTpps: "); Serial.println(OutputYAWPPS);
//


//    Serial.print(" | PWMKanan: "); Serial.print(speedR);
//    Serial.print(" | PWMKiri: "); Serial.print(speedL);
//    Serial.print(" | SetpointPPS: "); Serial.print(SetpointR);
//    Serial.print(" | "); Serial.print(SetpointL);
//    Serial.print(" | Freq: "); Serial.print(freqR);
//    Serial.print(" | "); Serial.print(freqL);
//    Serial.print(" | OutputPPS: "); Serial.print(OutputR);
//    Serial.print(" | "); Serial.print(OutputL);
//    Serial.print(" | Yaw: "); Serial.print(yaw);
//    Serial.print(" | OutputYAW: "); Serial.println(OutputYAWPPS);

}
