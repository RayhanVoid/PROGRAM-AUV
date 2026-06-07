//void ultrasonic(){
//Serial2.write(COM); // Kirim perintah pembacaan jarak
//  delay(100);
//
//  if (Serial2.available() >= 4) {
//    if (Serial2.read() == 0xFF) { // Header
//      buffer_RTT[0] = 0xFF;
//      for (int i = 1; i < 4; i++) {
//        buffer_RTT[i] = Serial2.read();
//      }
//
//      CS = buffer_RTT[0] + buffer_RTT[1] + buffer_RTT[2];
//
//      if (buffer_RTT[3] == (CS & 0xFF)) {
//        Distance_mm = (buffer_RTT[1] << 8) + buffer_RTT[2];
//        Distance = Distance_mm / 10.0; // Konversi mm ke cm
//
//        if (Distance > 0.0) {
//          LastDistance = Distance;
//        }
//      }
//    }
//  }
//
//  // Pilih nilai output (pakai nilai terakhir jika 0)
//  if (Distance > 0.0) {
//    OutputDistance = Distance;
//  } else {
//    OutputDistance = LastDistance;
//  }
//
//  // === Kalman Filter ===      
//  PU = PU + QU;
//  KU = PU / (PU + RU);
//  XU = XU + KU * (OutputDistance - XU);
//  PU = (1 - KU) * PU;
//  FilteredDistance = XU;
//
// 
//
//
// // InputNYELAM = 0;
//}
