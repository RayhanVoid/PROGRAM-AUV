//float baterai(){
//  SUM = 0;
//  for ( iB = 0; iB < NUM_SAMPLES; ++iB) {
//    SUM += analogRead(adcPin);
//    delay(5);
//  }
//
//  adcVal = SUM / (float)NUM_SAMPLES;
//
//  // Konversi nilai ADC ke volt
//  Vadc = adcVal * (VREF / 1023.0);
//
//  // Hitung tegangan baterai asli (setelah pembagi tegangan)
//  Vbat = Vadc * (R1B + R2B) / R2B;
//
//  // Koreksi hasil pengukuran
//  Vbat *= KOREKSI;
//
//  return Vbat;
//}
