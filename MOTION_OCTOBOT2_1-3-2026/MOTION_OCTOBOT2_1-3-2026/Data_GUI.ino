
 void datagui() {
  Serial.print("MAJU:"); Serial.print(elapsed);
  Serial.print(" MUNDUR:"); Serial.print(0);
  Serial.print(" SHFT_KANAN:"); Serial.print(sright);
  Serial.print(" SHFT_KIRI:"); Serial.print(sleft);

  Serial.print(" ROLL:"); Serial.print(jarak);
  Serial.print(" PITCH:"); Serial.print(STATE_AUTO);
  Serial.print(" YAW:"); Serial.print(yaw);
  Serial.print(" PRESS:"); Serial.println(depth_cm_final);

//  Serial.print(" X:"); Serial.print(XL);
//  Serial.print(" Y:"); Serial.print(YL);
//
//  Serial.print(" BATERAI1:"); Serial.print(Vbat_thruster_noisy);
//  Serial.print(" BATERAI2:"); Serial.println(Vbat_system_noisy);
}
