void Lokalisasi () {
  
 fwd = (maju1 + maju2)/2;
//fwd = maju / 2;
  backw = (mundur1 + mundur2)/2;
  sright = (kanan1 + kanan2)/2;
  sleft = (kiri1 + kiri2)/2;

//  yf = fwd;
  yf = (mf * fwd) + cf;

  yb = (mb * backw) + cb;

  yr = (mr * sright) + cr;

  yl = (ml * sleft) + cl;


  nilF = yf - prevforward; 
  nilB = yb - prevback;
  nilR = yr - prevsright;
  nilL = yl - prevsleft; 

  
  
  if (KananL) {
    YL -=sin(orientation) * (nilR); 
    XL +=cos(orientation) * (nilR);  
  } else if (KiriL) {
    YL +=sin(orientation) * (nilL); 
    XL -=cos(orientation)* (nilL);  
  } else if (MajuL){
    XL += (nilF) * sin(orientation);
    YL += (nilF) * cos(orientation);
  } else if (MundurL){
    XL -= (nilB) * sin(orientation);
    YL -= (nilB) * cos(orientation);
  }

  prevforward = yf;
  prevback = yb;
  prevsright = yr;
  prevsleft = yl;

//  Serial.print("Nilai X =");
//  Serial.print(x);
//  Serial.print("  ,Nilai Y =");
//  Serial.println(y);
  
}
