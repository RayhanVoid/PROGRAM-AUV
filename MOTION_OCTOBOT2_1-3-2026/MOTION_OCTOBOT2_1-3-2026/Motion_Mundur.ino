void Mundur(int setYAW, int setZ){

MajuL = false;
MundurL = true;
KananL = false;
KiriL = false; 

Nyelam(setZ);
 
SetpointYAWERR = setYAW;

SetpointR = nilY - OutputYAWPPS;
SetpointL = nilY + OutputYAWPPS;


pidYAWPPS.Compute();
pidR.Compute();
pidL.Compute();


    speedR = 1500 - OutputR;
    speedL = 1500 - OutputL;
    speedR = constrain(speedR, 1100, 1500);
    speedL = constrain(speedL, 1100, 1500);
    thrusterR.writeMicroseconds(speedR);
    thrusterL.writeMicroseconds(speedL);

}
