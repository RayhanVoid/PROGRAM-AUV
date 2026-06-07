 void PPS(){
  
  if (nilX > 1500) { m = 0.162; c = -236.2; }
  else if (nilX < 1500) { m = -0.162; c = 249.8; }
  else { m = 0; c = 0; }

  nilY = (m * nilX) + c;

  unsigned long now = millis();
  if (now - lastCalcTime >= interval) {
    noInterrupts();
    unsigned int countR = pulseCountR_PPS;
    unsigned int countL = pulseCountL_PPS;
    unsigned int countRXD = pulseCountRXD_PPS;
    unsigned int countLXD = pulseCountLXD_PPS;
    pulseCountR_PPS = 0;
    pulseCountL_PPS = 0;
    pulseCountRXD_PPS = 0;
    pulseCountLXD_PPS = 0;
    interrupts();

    freqR = countR / (interval / 1000.0);
    freqL = countL / (interval / 1000.0);
    freqRXD = countRXD / (interval / 1000.0);
    freqLXD = countLXD / (interval / 1000.0);
    InputR = freqR;
    InputL = freqL;
    InputRXD = freqRXD;
    InputLXD = freqLXD;
    lastCalcTime = now;
  }

 }
