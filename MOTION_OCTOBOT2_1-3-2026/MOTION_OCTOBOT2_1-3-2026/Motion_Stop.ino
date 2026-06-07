void Stop(){
  
MajuL = false;
MundurL = false;
KananL = false;
KiriL = false; 
MOVSLOW = false;
MOVFAST = false;

    thrusterDR.writeMicroseconds(1500);
    thrusterDL.writeMicroseconds(1500);
    thrusterBR.writeMicroseconds(1500);
    thrusterBL.writeMicroseconds(1500);
    thrusterR.writeMicroseconds(1500);
    thrusterL.writeMicroseconds(1500);
    thrusterRXD.writeMicroseconds(1500);
    thrusterLXD.writeMicroseconds(1500);

    
}
