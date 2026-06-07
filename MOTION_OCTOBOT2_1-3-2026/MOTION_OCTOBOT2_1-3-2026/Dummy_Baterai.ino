void dummybaterai() {
unsigned long currentMillis = millis();

  // Update setiap 0.5 detik
  if (currentMillis - lastUpdateDummy >= 500) {
    lastUpdateDummy = currentMillis;

    // Noise acak ±0.02V (dua angka di belakang koma)
    noiseThruster = random(-2, 3) / 100.0; // dari -0.02 sampai +0.02
    noiseSystem   = random(-2, 3) / 100.0;

    // Tambahkan noise
    Vbat_thruster_noisy = Vbat_thruster + noiseThruster;
    Vbat_system_noisy   = Vbat_system + noiseSystem;

    // Batasi nilai agar tidak keluar dari range
    Vbat_thruster_noisy = constrain(Vbat_thruster_noisy, 10.0, 16.8);
    Vbat_system_noisy   = constrain(Vbat_system_noisy, 10.0, 16.4);

  }
}
