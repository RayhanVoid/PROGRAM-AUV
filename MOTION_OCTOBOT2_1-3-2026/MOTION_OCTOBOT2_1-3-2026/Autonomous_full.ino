//enum AutoState {
//  DIVE_0,
//  RIGHT_0,
//  FORWARD_0,
//  DIVE_M90,
//  FORWARD_M90,
//  DIVE_180_A,
//  FORWARD_180_A,
//  DIVE_180_B,
//  FORWARD_180_B,
//  STOP_STATE
//};
//
//AutoState state = DIVE_0;
//
//void autonomous() {
//
//  t = millis() - tAutoStart;
//
//  switch (state) {
//
//    // 1. Nyelam 0°
//    case DIVE_0:
//      NyelamDiam(20, 0);
//      if (t >= 3000) {
//        state = RIGHT_0;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 2. Maju kanan
//    case RIGHT_0:
//      MAJUR(20, 0);
//      if (t >= 8000) {
//        state = FORWARD_0;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 3. Maju lurus 0°
//    case FORWARD_0:
//      MAJU(20, 0);
//      if (t >= 15000) {
//        state = DIVE_M90;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 4. Nyelam -90°
//    case DIVE_M90:
//      NyelamDiam(20, -90);
//      if (t >= 3000) {
//        state = FORWARD_M90;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 5. Maju -90°
//    case FORWARD_M90:
//      MAJU(20, -90);
//      if (t >= 10000) {
//        state = DIVE_180_A;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 6. Nyelam 180°
//    case DIVE_180_A:
//      NyelamDiam(20, 180);
//      if (t >= 3000) {
//        state = FORWARD_180_A;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 7. Maju 180°
//    case FORWARD_180_A:
//      MAJU(20, 180);
//      if (t >= 10000) {
//        state = DIVE_180_B;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 8. Nyelam 180° sebentar
//    case DIVE_180_B:
//      NyelamDiam(20, 180);
//      if (t >= 1000) {
//        state = FORWARD_180_B;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 9. Maju lagi 180°
//    case FORWARD_180_B:
//      MAJU(20, 180);
//      if (t >= 15000) {
//        state = STOP_STATE;
//        tAutoStart = millis();
//      }
//      break;
//
//    // 10. STOP
//    case STOP_STATE:
//      Stop();
//      break;
//  }
//}
