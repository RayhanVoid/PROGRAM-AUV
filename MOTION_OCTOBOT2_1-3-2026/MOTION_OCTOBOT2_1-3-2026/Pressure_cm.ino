void pressure2() {
   // ---------------------------------------
  // 0) Cek tombol zero (tidak pakai 'z' serial lagi)
  // ---------------------------------------
  checkZeroButton();

  // ---------------------------------------
  // 1) Baca ADC (dengan averaging)
  // ---------------------------------------
  int adcRaw12 = readADC_Avg(analogPinn, 16);
  int adcRaw1 = map(adcRaw12, 0, 4095, 0, 2047 );

  // ---------------------------------------
  // 2) Filter Kalman
  // ---------------------------------------
  P  = P + Q;
  Kf = P / (P + Rk);
  Z  = Z + Kf * (adcRaw1 - Z);
  P  = (1.0f - Kf) * P;

  // ---------------------------------------
  // 3) Moving Average
  // ---------------------------------------
  X_adc = movingAverage(Z);

  // ---------------------------------------
  // 4) Konversi ADC -> Tegangan
  // ---------------------------------------
  float v_adc    = (X_adc * ADC_VREF) / ADC_MAX;  // Volt di pin ADC
   v_sensor = v_adc * V_DIVIDER;             // Volt asli sensor

  // ---------------------------------------
  // 5) Kalibrasi ZERO (offset tegangan) dari tombol
  // ---------------------------------------
  if (reqZeroPressure) {
    V_ZERO    = v_sensor;   // tegangan saat ini dianggap 0 m
    isZeroSet = true;
    reqZeroPressure = false;

//    Serial.print("Zero SET @ ");
//    Serial.print(V_ZERO, 4);
//    Serial.println(" V (0 m).");
  }

  // Kalau belum zero, hanya tampilkan info mentah
  if (!isZeroSet) {
//    Serial.print("RAW: ");        Serial.print(adcRaw1);
//    Serial.print(" | Z(Kal): ");  Serial.print(Z, 1);
//    Serial.print(" | X(K+MA): "); Serial.print(X_adc, 1);
//    Serial.print(" | Vadc: ");    Serial.print(v_adc, 3);
//    Serial.print(" V | Vsens: "); Serial.print(v_sensor, 3);
//    Serial.println(" V | WAIT: tekan BUTTON untuk set 0 m");
    return;
  }

  // ---------------------------------------
  // 6) Tegangan -> Tekanan (bar) relatif ke V_ZERO
  // ---------------------------------------
  float p_bar_corr = 0.0f;
  if (V_PER_BAR > 1e-6f) {
    p_bar_corr = (v_sensor - V_ZERO) / V_PER_BAR;
    if (p_bar_corr < 0) p_bar_corr = 0;  // jangan negatif
  } else {
    p_bar_corr = 0.0f;
  }

  // ---------------------------------------
  // 7) Tekanan -> Kedalaman (m & cm), nilai MENTAH
  // ---------------------------------------
  float p_pa = p_bar_corr * 100000.0f;        // 1 bar = 100000 Pa
  depth_m    = p_pa / (RHO_WATER * GRAVITY);
  if (depth_m < 0) depth_m = 0;

  depth_cm   = (int)(depth_m * 100.0f + 0.5f);  // bulatkan ke cm terdekat
  depth_cm_raw = (float)depth_cm;         // simpan versi float untuk regresi

  // ---------------------------------------
  // 8) KOREKSI REGRESI: y = m * x + c
  // ---------------------------------------
  float depth_cm_cal = M_REG * depth_cm_raw + C_REG;  
  if (depth_cm_cal < 0.0f) {
    depth_cm_cal = 0.0f;
  }

  static float depth_cm_smooth = 0;   // harus static supaya mengingat nilai sebelumnya
  float alpha = 0.1;                  // 0.0–1.0, semakin kecil = lebih halus
  depth_cm_smooth = alpha * depth_cm_cal + (1.0 - alpha) * depth_cm_smooth;

  depth_cm_final = (int)(depth_cm_smooth + 0.5f);  // versi integer untuk PID

  

  // ---------------------------------------
  // 9) Tampilkan debug
  // ---------------------------------------
//  Serial.print("RAW: ");          Serial.print(adcRaw1);
//  Serial.print(" | Vsens: ");     Serial.print(v_sensor, 3);     Serial.print(" V");
//  Serial.print(" | Vzero: ");     Serial.print(V_ZERO, 3);       Serial.print(" V");
//  Serial.print(" | P: ");         Serial.print(p_bar_corr, 3);   Serial.print(" bar");
//  Serial.print(" | Depth_raw: "); Serial.print(depth_cm_raw);    Serial.print(" cm");
//  Serial.print(" | Depth_reg: "); Serial.print(depth_cm_cal, 2); Serial.print(" cm");
//  Serial.print(" | Depth_final: "); Serial.print(depth_cm_final); Serial.println(" cm");

  // Kalau buat PID, kamu bisa pakai:
  // int z_cm_for_pid = depth_cm_final;
  InputNYELAM = depth_cm_final;
  
}
