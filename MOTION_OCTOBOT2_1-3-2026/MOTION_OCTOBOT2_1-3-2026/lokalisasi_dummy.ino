  void dummy(){
  // ======== Buat data dummy setiap 1 detik ========
  if (millis() - lastUpdate >= 500) { // setiap 1 detik
    lastUpdate = millis();
    dmaju++;
    
  }

  }
