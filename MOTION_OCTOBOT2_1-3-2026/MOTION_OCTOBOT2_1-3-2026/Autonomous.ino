//QUALIFICATION//

// enum AutoState {
//  DIVE,
//  DIVE2,
//  FORWARD1,
//  TURN,
//  FORWARD2,
//  FORWARD3,
//  FORWARDR,
//  FORWARDL,
//  STOP_STATE
//};
//
//AutoState state = DIVE;
//
// void autonomous(){
////
////  MAJU(20,0);
//
////  int speedDR =  1508 + 25 + TRIMDR ;
////  int speedDL =  1510 + 25 + TRIMDL ;
////  int speedBR =  1512 + 35 + TRIMBR ;
////  int speedBL =  1507 + 35 + TRIMBL ;
////
////    thrusterDR.writeMicroseconds(speedDR); //1508 ATAU 1465<-NETRAL
////    thrusterDL.writeMicroseconds(speedDL); //1510 ATAU 1466<-NETRAL
////    thrusterBR.writeMicroseconds(speedBR); //1512 ATAU 1468<-NETRAL
////    thrusterBL.writeMicroseconds(speedBL); //1507 ATAU 1465<-NETRAL
////    thrusterR.writeMicroseconds(1510); //1510 ATAU 1467<-NETRAL
////    thrusterL.writeMicroseconds(1510); //1510 ATAU 1466<-NETRAL
////    thrusterRXD.writeMicrroseconds(1509); //1509 ATAU 1465<-NETRAL
////    thrusterLXD.writeMicroseconds(1507); //1507 ATAU 1463<-NETRAL
//
//  t = millis() - tAutoStart;
//
//    switch (state) {
//
//    // 1. Nyelam & stabil
//    case DIVE:
//      NyelamDiam(20, 0);
//      if (t >= 3000) {
//        state = FORWARD1;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 2. Maju lurus
//    case FORWARD1:
//      MAJU(20, 0);
//      if (t >= 20000) {
//        state = TURN;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 3. Putar balik 180° (IMU based)
//    case TURN:
//      NyelamDiam(30, 180);   // fungsi ini HARUS mutar yaw
//
//      // selesai putar jika yaw sudah dekat 180
//      if (abs(abs(yaw) - 180) < 3){
//        state = FORWARD2;
//        tAutoStart = millis();
//      }
//
//      // safety timeout (anti muter selamanya)
//      if (t > 1500) {
//        state = FORWARD2;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 4. Maju balik arah
//    case FORWARD2:
//      MAJU(20, 180);
//      if (t >= 8000) {
//        state = STOP_STATE;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 5. Stop
//    case STOP_STATE:
//      Stop();
//      break;
//
//
//  }
//}



//FULL MISSION//
enum AutoState {
  DIVE_0,
  RIGHT_0,
  DIVE_0_1,
  FORWARD_0,
  DIVE_M90,
  FORWARD_M90,
  DIVE_180_A,
  FORWARD_180_A,
  DIVE_180_B,
  FORWARD_180_B,
  STOP_STATE
};

AutoState state = DIVE_0;

void autonomous() {
  hitungSpeed();
  t = millis() - tAutoStart;
  jarak = (t / 1000.0) * speed_mps_actual;  // konversi ke meter

  switch (state) {
    // 1. Nyelam 0° (3 meter)
    case DIVE_0:
      NyelamDiam(20, 0);
       STATE_AUTO = 0;
      if (t >= 3000) {
        state = RIGHT_0;
        tAutoStart = millis();
      }
      break;

    // 2. Geser kanan 4 meter
    case RIGHT_0:
      MAJU(20, 30);
      STATE_AUTO = 1;
      if (jarak >= 5.0) {
        state = DIVE_0_1;
        tAutoStart = millis();
      }
      break;

      case DIVE_0_1:
      NyelamDiam(20, 0);
      STATE_AUTO = 2;
      if (t >= 5000) {
        state = FORWARD_0;
        tAutoStart = millis();
      }
      break;

    // 3. Maju 0° sejauh 7 meter
    case FORWARD_0:
       MAJU(20, 0);
       STATE_AUTO = 3;
      if (jarak >= 3.0) {
        state = DIVE_M90;
        tAutoStart = millis();
      }
      break;

    // 4. Nyelam -90° 2 meter
    case DIVE_M90:
      NyelamDiam(20, -90);
       STATE_AUTO = 4;
      if (t >= 1000) {
        state = FORWARD_M90;
        tAutoStart = millis();
      }
      break;

    // 5. Maju -90° 5 meter
    case FORWARD_M90:
      MAJU(20, -90);
      STATE_AUTO = 5;
      if (jarak >= 3.0) {
        state = DIVE_180_A;
        tAutoStart = millis();
      }
      break;

    // 6. Nyelam 180° 1.5 meter
    case DIVE_180_A:
      NyelamDiam(20, 180);
      STATE_AUTO = 6;
      if (t >= 1000) {
        state = FORWARD_180_A;
        tAutoStart = millis();
      }
      break;

    // 7. Maju 180° 5 meter
    case FORWARD_180_A:
      MAJU(20, 180);
      STATE_AUTO = 7;
      if (jarak >= 4.0) {
        state = DIVE_180_B;
        tAutoStart = millis();
      }
      break;

    // 8. Nyelam 180° 1 meter
    case DIVE_180_B:
      NyelamDiam(20, 720);
      if (t >= 10000) {
        state = FORWARD_180_B;
        tAutoStart = millis();
        STATE_AUTO = 8;
      }
      break;

    // 9. Maju 180° 3 meter
    case FORWARD_180_B:
      MAJU(20, 180);
      if (jarak >= 1.0) {
        state = STOP_STATE;
        STATE_AUTO = 9;
      }
      break;

    case STOP_STATE:
      Stop();
      STATE_AUTO = 10;
      break;
  }
}
